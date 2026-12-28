/* Convert a v1 static-RGBA hd_pack.bin into a v2 Dual-Index Live-Palette pack (indexed = 2).
 *
 * Each 32x32 HD texel is projected onto (idx0, idx1, weight) in 17 steps (0..16), preserving
 * smooth AI-upscaled anti-aliased edges while restoring 100% live DS palette lookup in
 * runtime/display.c (shared tilesets, BG3 layers, fades, animated tiles, palette-swapped enemies).
 *
 * Build: cc -O3 -pthread ps5/tools/convert_hd_livepal.c -o convert_hd_livepal
 * Usage: ./convert_hd_livepal <in_v1_hd_pack.bin> <out_v2_hd_pack.bin>
 *        python3 ps5/tools/pack_hd.py --stamp-sha256 <out_v2_hd_pack.bin>
 */
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TILE_BYTES 4096u
#define NUM_THREADS 8

typedef struct {
    char magic[8];
    uint32_t version, count, max_scale, data_offset, tile_bytes, reserved;
    uint8_t sha256[32];
} PackHeader;

typedef struct {
    uint64_t hash;
    uint8_t bytes[64];
    uint8_t bpp8, scale, indexed, pad;
    uint32_t data_idx;
} PackDiskEntry;

static const PackDiskEntry *g_in_entries;
static const uint8_t *g_in_blocks;
static uint32_t g_count;
static uint32_t *g_out_blocks;
static uint64_t g_total_err_sq[NUM_THREADS];
static uint64_t g_total_opaque[NUM_THREADS];
static uint32_t g_collapsed[NUM_THREADS];
static uint32_t g_bpp8_cnt[NUM_THREADS];

static inline int nat_px(const uint8_t *t, int bpp8, int x, int y) {
    if (bpp8) return t[y * 8 + x];
    uint8_t b = t[y * 4 + (x >> 1)];
    return (x & 1) ? (b >> 4) : (b & 15);
}

static void sort_u8(uint8_t *a, int n) {
    for (int i = 1; i < n; i++) {
        uint8_t v = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > v) { a[j + 1] = a[j]; j--; }
        a[j + 1] = v;
    }
}

static void convert_tile(uint32_t idx, int tid) {
    const PackDiskEntry *e = &g_in_entries[idx];
    const uint32_t *rgba = (const uint32_t *)(g_in_blocks + (size_t)e->data_idx * TILE_BYTES);
    uint32_t *out = g_out_blocks + (size_t)idx * 1024u;
    int bpp8 = e->bpp8;
    if (bpp8) g_bpp8_cnt[tid]++;

    uint8_t nat[64], present[256];
    memset(present, 0, sizeof present);
    int uniq[64], n_uniq = 0;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            int c = nat_px(e->bytes, bpp8, x, y);
            nat[y * 8 + x] = (uint8_t)c;
            if (c && !present[c]) {
                present[c] = 1;
                uniq[n_uniq++] = c;
            }
        }
    }

    int pal_r[256], pal_g[256], pal_b[256];
    uint8_t pal_ok[256];
    memset(pal_ok, 0, sizeof pal_ok);

    uint8_t sr[256], sg[256], sb[256];
    for (int ui = 0; ui < n_uniq; ui++) {
        int c = uniq[ui];
        int cnt = 0;
        for (int pass = 0; pass < 2 && cnt == 0; pass++) {
            int lo = pass == 0 ? 1 : 0, hi = pass == 0 ? 3 : 4;
            for (int y = 0; y < 8; y++) {
                for (int x = 0; x < 8; x++) {
                    if (nat[y * 8 + x] != c) continue;
                    for (int dy = lo; dy < hi; dy++) {
                        for (int dx = lo; dx < hi; dx++) {
                            uint32_t px = rgba[(y * 4 + dy) * 32 + (x * 4 + dx)];
                            if ((px >> 24) >= 128 && cnt < 256) {
                                sr[cnt] = (uint8_t)(px & 0xFF);
                                sg[cnt] = (uint8_t)((px >> 8) & 0xFF);
                                sb[cnt] = (uint8_t)((px >> 16) & 0xFF);
                                cnt++;
                            }
                        }
                    }
                }
            }
        }
        if (cnt > 0) {
            sort_u8(sr, cnt); sort_u8(sg, cnt); sort_u8(sb, cnt);
            pal_r[c] = sr[cnt / 2];
            pal_g[c] = sg[cnt / 2];
            pal_b[c] = sb[cnt / 2];
            pal_ok[c] = 1;
        }
    }

    int has_collapse = 0;
    for (int i = 0; i < n_uniq && !has_collapse; i++) {
        int a = uniq[i];
        if (!pal_ok[a]) continue;
        for (int j = i + 1; j < n_uniq; j++) {
            int b = uniq[j];
            if (!pal_ok[b]) continue;
            int dr = pal_r[a] - pal_r[b], dg = pal_g[a] - pal_g[b], db = pal_b[a] - pal_b[b];
            if (dr * dr + dg * dg + db * db < 25) { has_collapse = 1; break; }
        }
    }
    if (has_collapse) g_collapsed[tid]++;

    for (int v = 0; v < 32; v++) {
        int ny = v >> 2;
        for (int u = 0; u < 32; u++) {
            uint32_t px = rgba[v * 32 + u];
            if ((px >> 24) < 128) {
                out[v * 32 + u] = 0;
                continue;
            }
            int nx = u >> 2;
            int nc = nat[ny * 8 + nx];
            int cr = (int)(px & 0xFF), cg = (int)((px >> 8) & 0xFF), cb = (int)((px >> 16) & 0xFF);

            if (nc && pal_ok[nc]) {
                int dr = cr - pal_r[nc], dg = cg - pal_g[nc], db = cb - pal_b[nc];
                if (dr * dr + dg * dg + db * db <= 4) {
                    out[v * 32 + u] = (uint32_t)nc | ((uint32_t)nc << 8);
                    g_total_err_sq[tid] += (uint64_t)(dr * dr + dg * dg + db * db);
                    g_total_opaque[tid]++;
                    continue;
                }
            }

            int cand[64], n_cand = 0;
            for (int dy = -1; dy <= 1; dy++) {
                int yy = ny + dy;
                if (yy < 0 || yy >= 8) continue;
                for (int dx = -1; dx <= 1; dx++) {
                    int xx = nx + dx;
                    if (xx < 0 || xx >= 8) continue;
                    int c = nat[yy * 8 + xx];
                    if (!c || !pal_ok[c]) continue;
                    int dup = 0;
                    for (int k = 0; k < n_cand; k++) if (cand[k] == c) { dup = 1; break; }
                    if (!dup) cand[n_cand++] = c;
                }
            }
            if (n_cand == 0) {
                for (int ui = 0; ui < n_uniq; ui++)
                    if (pal_ok[uniq[ui]]) cand[n_cand++] = uniq[ui];
            }
            if (n_cand == 0) {
                int fb = nc ? nc : (n_uniq ? uniq[0] : 1);
                out[v * 32 + u] = (uint32_t)fb | ((uint32_t)fb << 8);
                g_total_opaque[tid]++;
                continue;
            }

            int best_score = 0x7fffffff, best_err = 0;
            int best_a = cand[0], best_b = cand[0], best_w = 0;

            for (int i = 0; i < n_cand; i++) {
                int a = cand[i];
                int dr = cr - pal_r[a], dg = cg - pal_g[a], db = cb - pal_b[a];
                int err = dr * dr + dg * dg + db * db;
                int score = err + (a == nc ? 0 : 2);
                if (score < best_score) {
                    best_score = score; best_err = err; best_a = a; best_b = a; best_w = 0;
                }
            }

            for (int i = 0; i < n_cand; i++) {
                int a = cand[i];
                for (int j = i + 1; j < n_cand; j++) {
                    int b = cand[j];
                    int vr = pal_r[b] - pal_r[a], vg = pal_g[b] - pal_g[a], vb = pal_b[b] - pal_b[a];
                    int len2 = vr * vr + vg * vg + vb * vb;
                    if (len2 < 16) continue;
                    int dot = (cr - pal_r[a]) * vr + (cg - pal_g[a]) * vg + (cb - pal_b[a]) * vb;
                    int w = (dot * 16 + (dot >= 0 ? len2 / 2 : -len2 / 2)) / len2;
                    if (w < 1) w = 1;
                    if (w > 15) w = 15;
                    int pr = (pal_r[a] * (16 - w) + pal_r[b] * w + 8) >> 4;
                    int pg = (pal_g[a] * (16 - w) + pal_g[b] * w + 8) >> 4;
                    int pb = (pal_b[a] * (16 - w) + pal_b[b] * w + 8) >> 4;
                    int dr = cr - pr, dg = cg - pg, db = cb - pb;
                    int err = dr * dr + dg * dg + db * db;
                    int score = err + 1 + ((a == nc || b == nc) ? 0 : 2);
                    if (score < best_score) {
                        best_score = score; best_err = err; best_a = a; best_b = b; best_w = w;
                    }
                }
            }
            out[v * 32 + u] = (uint32_t)best_a | ((uint32_t)best_b << 8) | ((uint32_t)best_w << 16);
            g_total_err_sq[tid] += (uint64_t)best_err;
            g_total_opaque[tid]++;
        }
    }
}

static void *worker(void *arg) {
    int tid = (int)(intptr_t)arg;
    for (uint32_t i = (uint32_t)tid; i < g_count; i += NUM_THREADS) convert_tile(i, tid);
    return NULL;
}

static uint64_t fnv_block(const uint8_t *p) {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < TILE_BYTES; i++) h = (h ^ p[i]) * 1099511628211ull;
    return h;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <in_v1_hd_pack.bin> <out_v2_hd_pack.bin>\n", argv[0]);
        return 1;
    }
    FILE *fi = fopen(argv[1], "rb");
    if (!fi) { perror("fopen in"); return 1; }
    fseek(fi, 0, SEEK_END);
    size_t fsz = (size_t)ftell(fi);
    fseek(fi, 0, SEEK_SET);
    uint8_t *buf = malloc(fsz);
    if (!buf || fread(buf, 1, fsz, fi) != fsz) { fprintf(stderr, "read failed\n"); return 1; }
    fclose(fi);

    PackHeader hdr;
    memcpy(&hdr, buf, sizeof hdr);
    if (memcmp(hdr.magic, "EGGHD01", 8) != 0 || hdr.tile_bytes != TILE_BYTES) {
        fprintf(stderr, "invalid EGGHD01 input pack header\n");
        return 1;
    }

    g_count = hdr.count;
    g_in_entries = (const PackDiskEntry *)(buf + sizeof hdr);
    g_in_blocks = buf + hdr.data_offset;
    g_out_blocks = malloc((size_t)g_count * TILE_BYTES);
    if (!g_out_blocks) { fprintf(stderr, "out of memory\n"); return 1; }

    pthread_t th[NUM_THREADS];
    for (int t = 0; t < NUM_THREADS; t++) pthread_create(&th[t], NULL, worker, (void *)(intptr_t)t);
    for (int t = 0; t < NUM_THREADS; t++) pthread_join(th[t], NULL);

    uint64_t err_sq = 0, opq = 0;
    uint32_t collapsed = 0, bpp8_cnt = 0;
    for (int t = 0; t < NUM_THREADS; t++) {
        err_sq += g_total_err_sq[t];
        opq += g_total_opaque[t];
        collapsed += g_collapsed[t];
        bpp8_cnt += g_bpp8_cnt[t];
    }

    uint32_t hcap = 1;
    while (hcap < g_count * 2) hcap <<= 1;
    uint32_t *htab = calloc(hcap, sizeof *htab);
    uint32_t *uniq_src = malloc((size_t)g_count * sizeof *uniq_src);
    uint64_t *uniq_h = malloc((size_t)g_count * sizeof *uniq_h);
    uint32_t n_uniq_blk = 0;

    PackDiskEntry *out_entries = malloc((size_t)g_count * sizeof *out_entries);
    for (uint32_t i = 0; i < g_count; i++) {
        out_entries[i] = g_in_entries[i];
        out_entries[i].indexed = 2;
        const uint8_t *blk = (const uint8_t *)(g_out_blocks + (size_t)i * 1024u);
        uint64_t h = fnv_block(blk);
        uint32_t s = (uint32_t)h & (hcap - 1);
        uint32_t found = 0;
        while (htab[s]) {
            uint32_t u = htab[s] - 1;
            if (uniq_h[u] == h && memcmp(g_out_blocks + (size_t)uniq_src[u] * 1024u, blk, TILE_BYTES) == 0) {
                found = u + 1;
                break;
            }
            s = (s + 1) & (hcap - 1);
        }
        if (!found) {
            uint32_t u = n_uniq_blk++;
            uniq_src[u] = i;
            uniq_h[u] = h;
            htab[s] = u + 1;
            found = u + 1;
        }
        out_entries[i].data_idx = found - 1;
    }

    PackHeader oh = hdr;
    oh.version = 2;
    size_t raw_off = sizeof oh + (size_t)g_count * sizeof *out_entries;
    oh.data_offset = (uint32_t)((raw_off + 4095u) & ~4095u);
    size_t pad = oh.data_offset - raw_off;
    memset(oh.sha256, 0, 32);

    FILE *fo = fopen(argv[2], "wb");
    if (!fo) { perror("fopen out"); return 1; }
    fwrite(&oh, 1, sizeof oh, fo);
    fwrite(out_entries, sizeof *out_entries, g_count, fo);
    if (pad) {
        uint8_t zeros[4096];
        memset(zeros, 0, pad);
        fwrite(zeros, 1, pad, fo);
    }
    for (uint32_t u = 0; u < n_uniq_blk; u++) {
        fwrite(g_out_blocks + (size_t)uniq_src[u] * 1024u, 1, TILE_BYTES, fo);
    }
    fclose(fo);

    double rms = opq ? (double)err_sq / (double)(opq * 3) : 0.0;
    printf("v2 Live-Palette Pack: %u keys (4bpp=%u, 8bpp=%u) -> %u unique 4K blocks | collapsed_v1_tiles=%u | mean_ch_sq_err=%.2f\n",
           g_count, g_count - bpp8_cnt, bpp8_cnt, n_uniq_blk, collapsed, rms);
    return 0;
}
