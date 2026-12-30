#!/usr/bin/env python3
"""PS5_EggOfTime Portable Windows Builder (zero-install, no WSL2 required).

Extracts the user's own CT.nds ROM with dsd.exe, recompiles to C11 with
recomp.py, compiles for PS5 Zen 2 with bundled Clang 18.1.8, runs the two-pass
RADV weak-symbol link with bundled ld.lld.exe, and signs dist/PPSA99395/eboot.bin
with bundled ps5-native-tool.exe.
"""
from __future__ import annotations

import concurrent.futures
import hashlib
import json
import os
import shlex
import shutil
import subprocess
import sys
import time
from pathlib import Path

KNOWN_ROMS = {
    "11f9e8204e484eab42181b210c9f214584be75bf": "USA (YQUE)",
    "a6c69d789a6f2e31b27fba950423bea3c2f30a37": "Europe (YQUP)",
    "afc91a3f1f6c1bd02845b76416239e4dabfae19f": "Japan (YQUJ)",
}

WRAP_NAMES = [
    "pthread_create", "pthread_join", "pthread_detach", "fclose", "fflush",
    "malloc", "calloc", "realloc", "free", "posix_memalign", "aligned_alloc",
    "memalign", "malloc_usable_size", "reallocf", "reallocarray", "getline",
    "getdelim",
]

PS5_DEFSYM_STATIC = [
    "qsort_r", "mkstemps", "openlog", "popen", "pclose", "open_memstream",
    "__xuname", "__assert", "__memset_chk", "regcomp", "regexec", "regfree",
    "regerror", "localtime_r", "newlocale", "freelocale", "strtod_l",
    "strtof_l", "dladdr", "utimensat", "localeconv_l", "strtoll_l",
    "strtoull_l", "strtold_l", "snprintf_l", "sscanf_l", "asprintf_l",
    "strcoll_l", "strxfrm_l", "strftime_l", "wcscoll_l", "wcsxfrm_l",
    "btowc_l", "wctob_l", "iswctype_l", "mbrlen_l", "mbrtowc_l",
    "mbsrtowcs_l", "mbsnrtowcs_l", "wcrtomb_l", "wcsnrtombs_l", "mbtowc_l",
    "___mb_cur_max_l", "___runetype_l", "___tolower_l", "___toupper_l",
    "__runes_for_locale", "catopen", "catgets", "catclose", "backtrace",
    "backtrace_symbols_fd", "__cxa_thread_atexit_impl",
    "arc4random", "arc4random_buf", "arc4random_uniform", "gmtime_r",
    "statvfs", "fstatvfs", "futimens", "clock_nanosleep", "getaddrinfo",
    "freeaddrinfo", "if_nameindex", "if_freenameindex", "opendir",
    "fdopendir", "readdir", "rewinddir", "dirfd", "closedir", "nl_langinfo",
    "nl_langinfo_l", "getpwuid_r", "posix_fallocate", "access", "openat",
    "unlinkat", "fchmodat", "fstatat", "mkdirat", "renameat", "memfd_create",
]

PS5_DEFSYM_OPTIONAL = ["localeconv", "strcasestr", "mkstemp", "readlink", "link", "symlink"]

SHIMS = [
    "isatty", "getresuid", "getresgid", "dl_iterate_phdr", "fchown", "fork",
    "vfork", "setsid", "pathconf", "getnameinfo", "gai_strerror", "lstat",
    "tmpfile", "clock_gettime", "mkstemp", "readlink",
]


def px(path: Path) -> str:
    return path.resolve().as_posix()


def rsp_quote(arg: str) -> str:
    escaped = arg.replace("\\", "\\\\").replace('"', '\\"')
    if any(ch in arg for ch in (' ', '\t', '"', "'")):
        return f'"{escaped}"'
    return arg


def write_rsp(path: Path, args: list[str]) -> None:
    path.write_text("\n".join(rsp_quote(a) for a in args) + "\n", encoding="utf-8")


def write_version_map(path: Path, symbols: list[str]) -> None:
    lines = ["{", "    local:"]
    lines.extend(f"        {s};" for s in symbols)
    lines.append("};")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def file_hash(path: Path, algo: str) -> str:
    h = hashlib.new(algo)
    with path.open("rb") as f:
        while True:
            chunk = f.read(1024 * 1024)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def run_checked(cmd: list[str], cwd: Path | None = None, capture: bool = False) -> subprocess.CompletedProcess[str]:
    proc = subprocess.run(
        cmd,
        cwd=str(cwd) if cwd else None,
        text=True,
        capture_output=capture,
    )
    if proc.returncode != 0:
        if capture:
            if proc.stdout:
                print(proc.stdout, file=sys.stderr)
            if proc.stderr:
                print(proc.stderr, file=sys.stderr)
        raise RuntimeError(f"Command failed (exit {proc.returncode}): {' '.join(cmd[:4])}")
    return proc


def compile_one_c(
    clang: Path,
    sdk: Path,
    kit: Path,
    work: Path,
    radv_inc: Path,
    src: Path,
) -> None:
    obj = work / "obj" / f"{src.name}.o"
    base_args = [
        px(clang),
        "--start-no-unused-arguments",
        "-target", "x86_64-sie-ps5",
        "-fvisibility-nodllstorageclass=default",
        "-isysroot", px(sdk),
        "-isystem", px(sdk / "target" / "include"),
        "-fno-stack-protector", "-fno-plt", "-femulated-tls",
        "-fdenormal-fp-math=ieee",
        "--end-no-unused-arguments",
        "-DEGG_PS5=1", "-DEGG_MEDIA=1", "-DEGG_SINGLE_SCREEN=1",
        "-DRT_GAME_LIB", "-D_longjmp=longjmp", "-D_setjmp=setjmp",
        "-DNDEBUG", "-std=c11", "-fPIC", "-g1",
        "-ffunction-sections", "-fdata-sections", "-fno-omit-frame-pointer",
        "-march=znver2", "-O1", "-w", "-fwrapv",
        f"-I{px(kit / 'include' / 'runtime')}",
        f"-I{px(work / 'gen')}",
        "-isystem", px(radv_inc),
        "-c", px(src),
        "-o", px(obj),
    ]
    probe = subprocess.run(base_args + ["-###"], text=True, capture_output=True)
    if probe.returncode != 0:
        raise RuntimeError(f"clang -### failed on {src.name}:\n{probe.stderr}")

    quoted_lines = [ln.strip() for ln in probe.stderr.splitlines() if ln.lstrip().startswith('"')]
    if len(quoted_lines) == 1 and '"-cc1"' in quoted_lines[0]:
        cc1_args = [a for a in shlex.split(quoted_lines[0], posix=True) if a != "-fno-use-init-array"]
        cc1_args[0] = str(clang)
        res = subprocess.run(cc1_args, text=True, capture_output=True)
    else:
        res = subprocess.run(base_args, text=True, capture_output=True)

    if res.returncode != 0:
        raise RuntimeError(f"Compile failed on {src.name}:\n{res.stderr or res.stdout}")


def nm_defined_symbols(llvm_nm: Path, files: list[Path], dynamic: bool = False) -> set[str]:
    cmd = [str(llvm_nm)]
    if dynamic:
        cmd.append("-D")
    cmd.append("--defined-only")
    cmd.extend(str(f) for f in files)
    res = subprocess.run(cmd, text=True, capture_output=True)
    syms: set[str] = set()
    for line in res.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 2 and not line.endswith(":"):
            syms.add(parts[-1])
    return syms


def nm_defined_text_symbols(llvm_nm: Path, archive: Path) -> set[str]:
    res = subprocess.run([str(llvm_nm), "--defined-only", str(archive)], text=True, capture_output=True)
    syms: set[str] = set()
    for line in res.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[-2] == "T":
            syms.add(parts[-1])
    return syms


def nm_undefined_dynsyms(llvm_nm: Path, elf: Path) -> tuple[set[str], set[str]]:
    res = run_checked([str(llvm_nm), "-D", "--undefined-only", str(elf)], capture=True)
    weak: set[str] = set()
    strong: set[str] = set()
    for line in res.stdout.splitlines():
        parts = line.split()
        if len(parts) < 2:
            continue
        sym_type, name = parts[0], parts[1].split("@", 1)[0]
        if sym_type == "w":
            weak.add(name)
        elif sym_type == "U":
            strong.add(name)
    return weak, strong


def nm_has_undefined(llvm_nm: Path, elf: Path, target_sym: str) -> bool:
    res = subprocess.run([str(llvm_nm), str(elf)], text=True, capture_output=True)
    for line in res.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[-2] == "U" and parts[-1] == target_sym:
            return True
    return False


def main(argv: list[str]) -> int:
    t0 = time.monotonic()
    kit = Path(__file__).resolve().parent
    rom_arg: str | None = None
    allow_unknown = False

    for arg in argv:
        if arg == "--allow-unknown-rom":
            allow_unknown = True
        elif arg in ("-h", "--help"):
            print("Usage: build.cmd [path\\to\\CT.nds] [--allow-unknown-rom]")
            return 0
        else:
            rom_arg = arg

    rom_path: Path | None = Path(rom_arg) if rom_arg else None
    if rom_path is None:
        for cand in (kit / "CT.nds", kit / "rom" / "CT.nds", Path.cwd() / "CT.nds"):
            if cand.is_file():
                rom_path = cand
                break

    if rom_path is None or not rom_path.is_file():
        print("ERROR: Chrono Trigger DS ROM (CT.nds) not found.", file=sys.stderr)
        print("Place CT.nds in this folder and double-click build.cmd.", file=sys.stderr)
        return 1

    rom_path = rom_path.resolve()
    sha1 = file_hash(rom_path, "sha1")
    if sha1 in KNOWN_ROMS:
        region = KNOWN_ROMS[sha1]
    elif allow_unknown:
        region = f"Custom/Patched (SHA-1 {sha1})"
    else:
        print(f"ERROR: Unrecognized ROM SHA-1: {sha1}", file=sys.stderr)
        print("Expected an unmodified Chrono Trigger DS dump (USA, Europe, or Japan).", file=sys.stderr)
        print("Re-run with --allow-unknown-rom only if you know your ROM is compatible.", file=sys.stderr)
        return 1

    print(f"==> Verified ROM: {rom_path} [{region}]", flush=True)

    # Bundled native Windows tools
    dsd = kit / "tools" / "dsd" / "dsd.exe"
    py_exe = kit / "toolchain" / "python" / "python.exe"
    llvm_bin = kit / "toolchain" / "llvm" / "bin"
    clang = llvm_bin / "clang-18.exe"
    lld = llvm_bin / "ld.lld.exe"
    llvm_nm = llvm_bin / "llvm-nm.exe"
    vulkan = kit / "toolchain" / "vulkan"
    sdk = kit / "toolchain" / "sdk"
    native_tool = vulkan / "build" / "host" / "ps5-native-tool.exe"
    radv_dir = vulkan / ".deps" / "native" / "radv-release"
    radv_archive = radv_dir / "lib" / "libvulkan_radeon.ps5.a"
    radv_inc = radv_dir / "include"
    builtins = kit / "prebuilt" / "libclang_rt.builtins-x86_64.a"
    platform_a = sdk / "target" / "lib" / "libps5platform.a"
    param_json = kit / "ps5" / "sce_sys" / "param.json"

    for req in (dsd, py_exe, clang, lld, llvm_nm, native_tool, radv_archive, builtins, platform_a, param_json):
        if not req.is_file():
            print(f"ERROR: Missing bundled tool/file: {req}", file=sys.stderr)
            return 2

    work = kit / "work"
    if work.exists():
        shutil.rmtree(work)
    for d in (kit / "build", work / "extract", work / "gen", work / "obj", work / "link"):
        d.mkdir(parents=True, exist_ok=True)

    # [1/4] Extract ROM
    print("==> [1/4] Extracting ARM9 binaries & overlays with dsd...", flush=True)
    run_checked([str(dsd), "rom", "extract", "--rom", str(rom_path), "--output-path", str(work / "extract")], capture=True)

    # [2/4] Recompile to C11
    print("==> [2/4] Recompiling game modules to C11...", flush=True)
    recomp_dir = kit / "tools" / "recomp"
    recomp_py = recomp_dir / "recomp.py"
    bootstrap = (
        "import runpy, sys; "
        "sys.path.insert(0, sys.argv[1]); "
        "sys.argv = sys.argv[2:]; "
        "runpy.run_path(sys.argv[0], run_name='__main__')"
    )
    run_checked([
        str(py_exe), "-I", "-c", bootstrap,
        str(recomp_dir), str(recomp_py),
        str(kit), str(work / "gen"), "--no-comments", "--extract", str(work / "extract"),
    ])

    # [3/4] Compile generated C11 modules in parallel
    gen_sources = sorted((work / "gen").glob("*.c"))
    jobs = os.cpu_count() or 4
    print(f"==> [3/4] Compiling {len(gen_sources)} recompiled C11 modules for PS5 (Zen 2, {jobs} threads)...", flush=True)
    done = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        futs = [pool.submit(compile_one_c, clang, sdk, kit, work, radv_inc, src) for src in gen_sources]
        for fut in concurrent.futures.as_completed(futs):
            fut.result()
            done += 1
            if done % 10 == 0 or done == len(gen_sources):
                print(f"    compiled {done}/{len(gen_sources)} modules", flush=True)

    # [4/4] Two-pass link & sign eboot.bin
    print("==> [4/4] Linking & signing PS5 eboot.bin (PPSA99395)...", flush=True)
    link_dir = work / "link"
    gen_objs = sorted((work / "obj").glob("*.o"))
    rt_objs = sorted((kit / "prebuilt" / "runtime").glob("*.o"))
    stub_dir = kit / "prebuilt" / "stubs"
    custom_stubs = [
        stub_dir / "libSceAgc.so",
        stub_dir / "libSceAgcDriver.so",
        stub_dir / "libSceMouse.so",
    ]
    sdk_lib = sdk / "target" / "lib"
    sdk_sos = sorted(sdk_lib.glob("*.so"))

    platform_text_syms = nm_defined_text_symbols(llvm_nm, platform_a)
    platform_defsyms = list(PS5_DEFSYM_STATIC)
    for opt in PS5_DEFSYM_OPTIONAL:
        if f"ps5_{opt}" in platform_text_syms:
            platform_defsyms.append(opt)

    radv_local_map = link_dir / "radv-platform-local.map"
    write_version_map(radv_local_map, platform_defsyms)
    shims_local_map = link_dir / "shims-local.map"
    write_version_map(shims_local_map, SHIMS)

    common_flags: list[str] = [
        "-m", "elf_x86_64", "-pie",
        "-T", px(vulkan / "tooling" / "psbc" / "ps5-pie-unwind.ld"),
        "-L", px(vulkan / "tooling" / "native"),
        "--eh-frame-hdr",
        "-z", "max-page-size=0x4000",
        "-mllvm", "-emulated-tls",
    ]
    for w in WRAP_NAMES:
        common_flags.append(f"--wrap={w}")
    for d in platform_defsyms:
        common_flags.append(f"--defsym={d}=ps5_{d}")
    common_flags.extend(["--version-script", px(radv_local_map)])
    for s in SHIMS:
        common_flags.append(f"--defsym={s}=ps5dl_{s}")
    common_flags.extend(["--version-script", px(shims_local_map)])

    tail_args: list[str] = [
        "--version-script", px(vulkan / "tooling" / "native" / "app-symbols.map"),
        "--exclude-libs=ALL",
        "-e", "_start",
        "-o", px(link_dir / "llvm-pie.elf"),
        px(kit / "prebuilt" / "app_crt.o"),
        "--start-group",
        "--whole-archive", px(kit / "prebuilt" / "libps5_platform.a"), "--no-whole-archive",
        *(px(o) for o in gen_objs),
        *(px(o) for o in rt_objs),
        px(kit / "prebuilt" / "libSDL3.a"),
        px(kit / "prebuilt" / "librl_achievements.a"),
        px(kit / "prebuilt" / "libxbrz.a"),
        px(kit / "prebuilt" / "ffmpeg" / "libavformat.a"),
        px(kit / "prebuilt" / "ffmpeg" / "libavcodec.a"),
        px(kit / "prebuilt" / "ffmpeg" / "libswscale.a"),
        px(kit / "prebuilt" / "ffmpeg" / "libswresample.a"),
        px(kit / "prebuilt" / "ffmpeg" / "libavutil.a"),
    ]
    cxx_exp = sdk_lib / "libc++experimental.a"
    if cxx_exp.is_file():
        tail_args.append(px(cxx_exp))
    tail_args.extend([
        "--end-group",
        *(px(st) for st in custom_stubs),
        "-L", px(sdk_lib),
        "--whole-archive", px(radv_archive), "--no-whole-archive",
        "--start-group",
        px(sdk_lib / "libc++.a"),
        px(sdk_lib / "libc++abi.a"),
        px(sdk_lib / "libunwind.a"),
        px(builtins),
        px(platform_a),
        "--end-group",
        "--as-needed",
        *(px(so) for so in sdk_sos),
        "--hash-style=gnu",
    ])

    llvm_pie = link_dir / "llvm-pie.elf"
    pass1_rsp = link_dir / "link-pass1.rsp"
    write_rsp(pass1_rsp, common_flags + tail_args)
    run_checked([str(lld), "--rsp-quoting=posix", f"@{px(pass1_rsp)}"])

    # Pass 2: zero remaining weak undefined Mesa dispatch symbols
    all_stub_sos = sdk_sos + custom_stubs
    defined_all_stubs = nm_defined_symbols(llvm_nm, all_stub_sos, dynamic=True)
    weak_undefs, _ = nm_undefined_dynsyms(llvm_nm, llvm_pie)
    weak_to_zero = sorted(weak_undefs - defined_all_stubs)

    if weak_to_zero:
        weak_local_map = link_dir / "weak-local.map"
        write_version_map(weak_local_map, weak_to_zero)
        pass2_args = (
            common_flags
            + [f"--defsym={sym}=0" for sym in weak_to_zero]
            + ["--version-script", px(weak_local_map)]
            + tail_args
        )
        pass2_rsp = link_dir / "link-pass2.rsp"
        write_rsp(pass2_rsp, pass2_args)
        run_checked([str(lld), "--rsp-quoting=posix", f"@{px(pass2_rsp)}"])

    # Safety checks matching link-title.sh
    if "ps5_localeconv" in platform_text_syms and nm_has_undefined(llvm_nm, llvm_pie, "localeconv"):
        raise RuntimeError("localeconv is not bound to ps5_localeconv")

    _, strong_undefs = nm_undefined_dynsyms(llvm_nm, llvm_pie)
    loaded_stubs = [
        so for so in all_stub_sos
        if so.name not in ("libkernel_sys.so", "libScePosixForWebKit.so")
    ]
    defined_loaded = nm_defined_symbols(llvm_nm, loaded_stubs, dynamic=True)
    null_imports = sorted(strong_undefs - defined_loaded)
    if null_imports:
        raise RuntimeError("Imports no loaded PS5 module exports (null at runtime): " + " ".join(null_imports))

    # Convert PIE ELF -> PS5 ELF -> Signed FSELF
    eboot_elf_new = link_dir / "eboot.elf.new"
    run_checked([
        str(native_tool), "link",
        "--in", str(llvm_pie),
        "--out", str(eboot_elf_new),
        "--stub-dir", str(sdk_lib),
        "--stub", str(custom_stubs[0]),
        "--stub", str(custom_stubs[1]),
        "--stub", str(custom_stubs[2]),
        "--module-sdk", "0x02000009",
        "--companion-sdk", "0x08050001",
        "--file-name", "eboot.elf",
    ])

    param = json.loads(param_json.read_text(encoding="utf-8"))
    title_id = param["titleId"]
    app = kit / "dist" / title_id
    (app / "sce_sys").mkdir(parents=True, exist_ok=True)
    (app / "sce_module").mkdir(parents=True, exist_ok=True)
    (app / "rom").mkdir(parents=True, exist_ok=True)
    (app / "licenses").mkdir(parents=True, exist_ok=True)

    eboot_bin = app / "eboot.bin"
    run_checked([
        str(native_tool), "self", "--sign",
        "--in", str(eboot_elf_new),
        "--out", str(eboot_bin),
        "--magic", "0x1D3D154F",
    ])
    run_checked([str(native_tool), "self", "--inspect", "--file", str(eboot_bin)], capture=True)

    # Verify libc.prx SHA-256 and stage title directory
    libc_src = vulkan / "runtime" / "libc.prx"
    libc_sha_expected = (vulkan / "runtime" / "libc.prx.sha256").read_text(encoding="utf-8").split()[0].lower()
    libc_sha_actual = file_hash(libc_src, "sha256").lower()
    if libc_sha_actual != libc_sha_expected:
        raise RuntimeError(f"libc.prx SHA-256 mismatch: expected {libc_sha_expected}, got {libc_sha_actual}")

    shutil.copy2(libc_src, app / "sce_module" / "libc.prx")
    shutil.copy2(param_json, app / "sce_sys" / "param.json")
    for asset in ("icon0.png", "pic0.dds", "pic1.dds", "snd0.at9"):
        src_asset = kit / "ps5" / "sce_sys" / asset
        if src_asset.is_file():
            shutil.copy2(src_asset, app / "sce_sys" / asset)

    shutil.copy2(kit / "ps5" / "lights.txt", app / "lights.txt")

    shutil.copy2(llvm_pie, kit / "build" / "last-title.elf")
    shutil.copy2(rom_path, app / "rom" / "CT.nds")
    mods_src = kit / "res" / "mods"
    if mods_src.is_dir():
        shutil.copytree(mods_src, app / "mods", dirs_exist_ok=True)
    if (kit / "SOURCE.txt").is_file():
        shutil.copy2(kit / "SOURCE.txt", app / "SOURCE.txt")
    for lic in sorted((kit / "licenses").glob("*")):
        if lic.is_file():
            shutil.copy2(lic, app / "licenses" / lic.name)

    elapsed = time.monotonic() - t0
    eb_sha = file_hash(eboot_bin, "sha256")
    print(f"==> {title_id}: {app} (eboot.bin {eboot_bin.stat().st_size} bytes, SHA-256 {eb_sha})")
    print("")
    print("================================================================")
    print(f"SUCCESS in {elapsed:.1f}s! Ready-to-install PS5 folder created at:")
    print(f"  {app}")
    print("")
    print("Next steps:")
    print("  1. Upload ONLY the dist\\PPSA99395 folder to /data/homebrew/PPSA99395/ on your PS5")
    print("     (using PS5Upload File Explorer or FTP - not Stream & Install).")
    print("  2. Mount with ShadowMountPlus and launch Egg of Time.")
    print("  3. Saves, states, trophies, settings & logs are written to /data/eggoftime/.")
    print("================================================================")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except Exception as exc:
        print(f"\nERROR: {exc}", file=sys.stderr)
        sys.exit(1)
