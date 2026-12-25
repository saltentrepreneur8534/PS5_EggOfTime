#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

__attribute__((weak)) extern const char __ehdr_start[];

#define RING_SLOTS 48
#define RING_LEN   160

static char ring_lines[RING_SLOTS][RING_LEN];
static volatile unsigned ring_seq;
static volatile sig_atomic_t in_crash;

void ps5_crash_note(const char *line) {
    if (!line || !line[0]) return;
    unsigned idx = __sync_fetch_and_add(&ring_seq, 1u) % RING_SLOTS;
    size_t i = 0;
    while (i + 1 < RING_LEN && line[i] && line[i] != '\n' && line[i] != '\r') {
        ring_lines[idx][i] = line[i];
        i++;
    }
    ring_lines[idx][i] = '\0';
}

static void raw_write_all(int fd, const char *s, size_t n) {
    while (n > 0) {
        ssize_t w = write(fd, s, n);
        if (w <= 0) break;
        s += (size_t)w;
        n -= (size_t)w;
    }
}

static void emit_str(int fd, const char *s) {
    size_t n = 0;
    while (s[n]) n++;
    if (fd >= 0) raw_write_all(fd, s, n);
    raw_write_all(STDERR_FILENO, s, n);
}

static void emit_hex64(int fd, uint64_t v) {
    static const char hex[] = "0123456789abcdef";
    char buf[18];
    buf[0] = '0';
    buf[1] = 'x';
    for (int i = 0; i < 16; i++) buf[2 + i] = hex[(v >> (60 - i * 4)) & 0xFu];
    if (fd >= 0) raw_write_all(fd, buf, 18);
    raw_write_all(STDERR_FILENO, buf, 18);
}

static void emit_dec(int fd, int v) {
    char buf[24];
    int n = 0;
    unsigned u;
    if (v < 0) {
        buf[n++] = '-';
        u = (unsigned)(-(v + 1)) + 1u;
    } else {
        u = (unsigned)v;
    }
    char rev[16];
    int r = 0;
    do {
        rev[r++] = (char)('0' + (u % 10u));
        u /= 10u;
    } while (u);
    while (r > 0) buf[n++] = rev[--r];
    if (fd >= 0) raw_write_all(fd, buf, (size_t)n);
    raw_write_all(STDERR_FILENO, buf, (size_t)n);
}

static const char *sig_name(int sig) {
    switch (sig) {
    case SIGSEGV: return "SIGSEGV";
    case SIGBUS:  return "SIGBUS";
    case SIGILL:  return "SIGILL";
    case SIGFPE:  return "SIGFPE";
    case SIGABRT: return "SIGABRT";
    default:      return "SIGNAL";
    }
}

static void ps5_crash_handler(int sig, siginfo_t *info, void *ctx) {
    if (in_crash) _exit(128 + sig);
    in_crash = 1;

    int fd = open("/data/eggoftime/crash.log", O_WRONLY | O_CREAT | O_TRUNC, 0666);
    uint64_t base = (uint64_t)(uintptr_t)__ehdr_start;
    uint64_t anchor = (uint64_t)(uintptr_t)&ps5_crash_handler;
    uint64_t si_addr = info ? (uint64_t)(uintptr_t)info->si_addr : 0;

    emit_str(fd, "=== PS5_EggOfTime Crash Report ===\n");
    emit_str(fd, "signal: "); emit_str(fd, sig_name(sig));
    emit_str(fd, " ("); emit_dec(fd, sig); emit_str(fd, ")");
    if (info) { emit_str(fd, " si_code="); emit_dec(fd, info->si_code); }
    emit_str(fd, " si_addr="); emit_hex64(fd, si_addr); emit_str(fd, "\n");
    emit_str(fd, "ehdr_base="); emit_hex64(fd, base);
    emit_str(fd, " anchor="); emit_hex64(fd, anchor); emit_str(fd, "\n");

    uint64_t rip = 0, rsp = 0, rbp = 0, mc_addr = 0;
    if (ctx) {
        const ucontext_t *uc = (const ucontext_t *)ctx;
        rip = (uint64_t)uc->uc_mcontext.mc_rip;
        rsp = (uint64_t)uc->uc_mcontext.mc_rsp;
        rbp = (uint64_t)uc->uc_mcontext.mc_rbp;
        mc_addr = (uint64_t)uc->uc_mcontext.mc_addr;
        emit_str(fd, "rip="); emit_hex64(fd, rip);
        if (base && rip >= base) {
            emit_str(fd, " (offset "); emit_hex64(fd, rip - base); emit_str(fd, ")");
        }
        emit_str(fd, "\n");
        emit_str(fd, "rsp="); emit_hex64(fd, rsp);
        emit_str(fd, " rbp="); emit_hex64(fd, rbp);
        emit_str(fd, " mc_addr="); emit_hex64(fd, mc_addr);
        emit_str(fd, "\n");
    }

    emit_str(fd, "--- last log lines ---\n");
    unsigned total = ring_seq;
    unsigned count = total < RING_SLOTS ? total : RING_SLOTS;
    unsigned start = total - count;
    for (unsigned i = 0; i < count; i++) {
        const char *l = ring_lines[(start + i) % RING_SLOTS];
        if (l[0]) {
            emit_str(fd, "  ");
            emit_str(fd, l);
            emit_str(fd, "\n");
        }
    }

    emit_str(fd, "--- backtrace (rbp chain) ---\n");
    for (int i = 0; i < 24 && rbp >= 0x100000ULL && (rbp & 7ULL) == 0; i++) {
        const uint64_t *frame = (const uint64_t *)(uintptr_t)rbp;
        uint64_t next_rbp = frame[0];
        uint64_t ret_addr = frame[1];
        if (!ret_addr) break;
        emit_str(fd, "  #"); emit_dec(fd, i); emit_str(fd, " ");
        emit_hex64(fd, ret_addr);
        if (base && ret_addr >= base) {
            emit_str(fd, " (offset "); emit_hex64(fd, ret_addr - base); emit_str(fd, ")");
        }
        emit_str(fd, "\n");
        if (next_rbp <= rbp || next_rbp - rbp > 0x1000000ULL) break;
        rbp = next_rbp;
    }

    if (fd >= 0) close(fd);
    _exit(128 + sig);
}

void ps5_crashlog_write_fatal(const char *msg) {
    if (in_crash) return;
    in_crash = 1;
    int fd = open("/data/eggoftime/crash.log", O_WRONLY | O_CREAT | O_TRUNC, 0666);
    uint64_t base = (uint64_t)(uintptr_t)__ehdr_start;
    emit_str(fd, "=== PS5_EggOfTime Fatal Report ===\n");
    emit_str(fd, "ehdr_base="); emit_hex64(fd, base); emit_str(fd, "\n");
    if (msg && msg[0]) {
        emit_str(fd, "fatal: "); emit_str(fd, msg); emit_str(fd, "\n");
    }
    emit_str(fd, "--- last log lines ---\n");
    unsigned total = ring_seq;
    unsigned count = total < RING_SLOTS ? total : RING_SLOTS;
    unsigned start = total - count;
    for (unsigned i = 0; i < count; i++) {
        const char *l = ring_lines[(start + i) % RING_SLOTS];
        if (l[0]) {
            emit_str(fd, "  "); emit_str(fd, l); emit_str(fd, "\n");
        }
    }
    if (fd >= 0) close(fd);
}

void ps5_crashlog_install(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = ps5_crash_handler;
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    sigemptyset(&sa.sa_mask);
    static const int sigs[] = {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT};
    for (size_t i = 0; i < sizeof sigs / sizeof sigs[0]; i++) {
        sigaction(sigs[i], &sa, NULL);
    }
}
