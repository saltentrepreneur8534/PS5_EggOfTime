#!/usr/bin/env bash
# Cross-compile Zenju's xBRZ 1.9 (GPL-3.0) with ABGR8888 channel order and a 4-thread Zen 2 pool for PS5.
#   ps5/tools/setup-xbrz.sh      builds into .deps/xbrz-ps5/{include,lib} and prints the path
set -euo pipefail

ps5=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
root=$(dirname "$ps5")
vulkan=$(cd -- "${PS5_VULKAN_DIR:-$root/../PS5_Vulkan}" && pwd)
if [[ -f "$vulkan/.deps/native/ps5-payload-sdk/toolchain/prospero.cmake" ]]; then
    sdk="$vulkan/.deps/native/ps5-payload-sdk"
else
    sdk=$(bash "$ps5/tools/setup-sdk.sh")
fi
export PS5_PAYLOAD_SDK="$sdk"

VERSION=1.9
SHA256=b2dff73b3abd24a18a7cde78d5ff5ed8f0922296dce6ed734dce2264cd0a0fc9
WORK="$root/.deps/xbrz"
OUT="$root/.deps/xbrz-ps5"
ZIP="$WORK/xBRZ_${VERSION}.zip"
STAMP="xbrz-${VERSION}-znver2-abgr-mt-v2"

if [[ -f "$OUT/.ps5-xbrz" && $(<"$OUT/.ps5-xbrz") == "$STAMP" && -f "$OUT/lib/libxbrz.a" ]]; then
    echo "$OUT"
    exit 0
fi

mkdir -p "$WORK"
if [[ ! -f "$ZIP" ]]; then
    echo "==> Downloading xBRZ $VERSION..." >&2
    curl -sSLfo "$ZIP" "https://sourceforge.net/projects/xbrz/files/xBRZ/xBRZ_${VERSION}.zip/download"
fi
echo "$SHA256  $ZIP" | sha256sum -c - >&2

SRC="$WORK/build-src"
rm -rf "$SRC" "$OUT"
mkdir -p "$SRC" "$OUT/include" "$OUT/lib"
python3 -c 'import zipfile,sys; zipfile.ZipFile(sys.argv[1]).extractall(sys.argv[2])' "$ZIP" "$SRC"

# Adapt xbrz_tools.h for SDL_PIXELFORMAT_ABGR8888 (0xAABBGGRR) and preserve 0xFF alpha on RGB output
python3 - "$SRC/xbrz_tools.h" << 'PY'
import sys
from pathlib import Path

p = Path(sys.argv[1])
txt = p.read_text(encoding="utf-8")
old = """inline unsigned char getAlpha(uint32_t pix) { return getByte<3>(pix); }
inline unsigned char getRed  (uint32_t pix) { return getByte<2>(pix); }
inline unsigned char getGreen(uint32_t pix) { return getByte<1>(pix); }
inline unsigned char getBlue (uint32_t pix) { return getByte<0>(pix); }

inline uint32_t makePixel(uint32_t a, uint32_t r, uint32_t g, uint32_t b) { return (a << 24) | (r << 16) | (g << 8) | b; }
inline uint32_t makePixel(            uint32_t r, uint32_t g, uint32_t b) { return             (r << 16) | (g << 8) | b; }"""

new = """inline unsigned char getAlpha(uint32_t pix) { return getByte<3>(pix); }
inline unsigned char getBlue (uint32_t pix) { return getByte<2>(pix); }
inline unsigned char getGreen(uint32_t pix) { return getByte<1>(pix); }
inline unsigned char getRed  (uint32_t pix) { return getByte<0>(pix); }

inline uint32_t makePixel(uint32_t a, uint32_t r, uint32_t g, uint32_t b) { return (a << 24) | (b << 16) | (g << 8) | r; }
inline uint32_t makePixel(            uint32_t r, uint32_t g, uint32_t b) { return 0xFF000000u | (b << 16) | (g << 8) | r; }"""

assert old in txt, "xbrz_tools.h channel helper anchor not found"
p.write_text(txt.replace(old, new, 1), encoding="utf-8", newline="\n")
PY

cat > "$OUT/include/ps5_xbrz.h" << 'HDR'
#ifndef PS5_XBRZ_H
#define PS5_XBRZ_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Scale an ABGR8888 (0xAABBGGRR) buffer 4x with xBRZ 1.9 across Zen 2 worker threads.
 * has_alpha = 0: opaque screen (fast RGB path, 0xFF alpha preserved).
 * has_alpha = 1: transparent sprite/UI layer (alpha-aware ARGB path with empty-row skip). */
void ps5_xbrz_scale4(const uint32_t *src, int w, int h, uint32_t *dst, int has_alpha);
#ifdef __cplusplus
}
#endif
#endif
HDR

cat > "$SRC/ps5_xbrz_wrap.cpp" << 'CPP'
#include "ps5_xbrz.h"
#include "xbrz.h"
#include <pthread.h>
#include <string.h>

namespace {
constexpr int kWorkers = 3; /* + calling thread = 4 parallel Zen 2 threads */

struct Pool {
    pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
    pthread_cond_t cv_go = PTHREAD_COND_INITIALIZER;
    pthread_cond_t cv_done = PTHREAD_COND_INITIALIZER;
    pthread_t threads[kWorkers]{};
    bool initialized = false;
    uint64_t gen = 0;
    int pending = 0;

    const uint32_t *src = nullptr;
    uint32_t *dst = nullptr;
    int w = 0;
    int h = 0;
    xbrz::ColorFormat fmt = xbrz::ColorFormat::rgb;
    int y0[kWorkers]{};
    int y1[kWorkers]{};
};

Pool g_pool;

void *worker_main(void *arg) {
    int id = static_cast<int>(reinterpret_cast<intptr_t>(arg));
    uint64_t my_gen = 0;
    for (;;) {
        pthread_mutex_lock(&g_pool.mtx);
        while (g_pool.gen == my_gen) {
            pthread_cond_wait(&g_pool.cv_go, &g_pool.mtx);
        }
        my_gen = g_pool.gen;
        const uint32_t *src = g_pool.src;
        uint32_t *dst = g_pool.dst;
        int w = g_pool.w;
        int h = g_pool.h;
        xbrz::ColorFormat fmt = g_pool.fmt;
        int y0 = g_pool.y0[id];
        int y1 = g_pool.y1[id];
        pthread_mutex_unlock(&g_pool.mtx);

        if (y0 < y1) {
            xbrz::scale(4, src, dst, w, h, fmt, xbrz::ScalerCfg(), y0, y1);
        }

        pthread_mutex_lock(&g_pool.mtx);
        if (--g_pool.pending == 0) {
            pthread_cond_signal(&g_pool.cv_done);
        }
        pthread_mutex_unlock(&g_pool.mtx);
    }
    return nullptr;
}

void ensure_init() {
    if (g_pool.initialized) return;
    /* Warm up xBRZ's static YCbCr lookup tables once on the calling thread */
    uint32_t dummy_src[4] = {0xFF000000u, 0xFF000000u, 0xFF000000u, 0xFF000000u};
    uint32_t dummy_dst[64];
    xbrz::scale(4, dummy_src, dummy_dst, 2, 2, xbrz::ColorFormat::rgb);
    xbrz::scale(4, dummy_src, dummy_dst, 2, 2, xbrz::ColorFormat::argb);
    for (int i = 0; i < kWorkers; i++) {
        pthread_create(&g_pool.threads[i], nullptr, worker_main,
                       reinterpret_cast<void *>(static_cast<intptr_t>(i)));
    }
    g_pool.initialized = true;
}

bool row_has_pixels(const uint32_t *row, int w) {
    for (int x = 0; x < w; x++) {
        if (row[x] != 0) return true;
    }
    return false;
}
} // namespace

extern "C" void ps5_xbrz_scale4(const uint32_t *src, int w, int h, uint32_t *dst, int has_alpha) {
    if (!src || !dst || w <= 0 || h <= 0) return;
    ensure_init();

    int r0 = 0;
    int r1 = h;
    xbrz::ColorFormat fmt = has_alpha ? xbrz::ColorFormat::argb : xbrz::ColorFormat::rgb;

    if (has_alpha) {
        int first = -1, last = -1;
        for (int y = 0; y < h; y++) {
            if (row_has_pixels(src + static_cast<size_t>(y) * w, w)) {
                first = y;
                break;
            }
        }
        if (first < 0) {
            memset(dst, 0, static_cast<size_t>(w) * 4 * static_cast<size_t>(h) * 4 * sizeof(uint32_t));
            return;
        }
        for (int y = h - 1; y >= first; y--) {
            if (row_has_pixels(src + static_cast<size_t>(y) * w, w)) {
                last = y;
                break;
            }
        }
        r0 = (first > 0) ? first - 1 : 0;
        r1 = (last + 2 < h) ? last + 2 : h;
        const size_t dst_row_bytes = static_cast<size_t>(w) * 4 * sizeof(uint32_t);
        if (r0 > 0) {
            memset(dst, 0, static_cast<size_t>(r0) * 4 * dst_row_bytes);
        }
        if (r1 < h) {
            memset(dst + static_cast<size_t>(r1) * 4 * static_cast<size_t>(w) * 4, 0,
                   static_cast<size_t>(h - r1) * 4 * dst_row_bytes);
        }
    }

    const int rows = r1 - r0;
    if (rows < 32) {
        xbrz::scale(4, src, dst, w, h, fmt, xbrz::ScalerCfg(), r0, r1);
        return;
    }

    const int total = kWorkers + 1;
    pthread_mutex_lock(&g_pool.mtx);
    g_pool.src = src;
    g_pool.dst = dst;
    g_pool.w = w;
    g_pool.h = h;
    g_pool.fmt = fmt;
    for (int i = 0; i < kWorkers; i++) {
        g_pool.y0[i] = r0 + (rows * i) / total;
        g_pool.y1[i] = r0 + (rows * (i + 1)) / total;
    }
    const int main_y0 = r0 + (rows * kWorkers) / total;
    g_pool.pending = kWorkers;
    g_pool.gen++;
    pthread_cond_broadcast(&g_pool.cv_go);
    pthread_mutex_unlock(&g_pool.mtx);

    xbrz::scale(4, src, dst, w, h, fmt, xbrz::ScalerCfg(), main_y0, r1);

    pthread_mutex_lock(&g_pool.mtx);
    while (g_pool.pending > 0) {
        pthread_cond_wait(&g_pool.cv_done, &g_pool.mtx);
    }
    pthread_mutex_unlock(&g_pool.mtx);
}
CPP

CXXFLAGS=(
    -std=c++17 -O3 -DNDEBUG -fPIC -g1
    -march=znver2 -ffunction-sections -fdata-sections
    -fno-omit-frame-pointer -fno-stack-protector -fno-plt -femulated-tls
    -fdenormal-fp-math=ieee -fno-exceptions -fno-rtti
    "-I$SRC" "-I$OUT/include"
    "-ffile-prefix-map=$vulkan=/build/PS5_Vulkan" "-ffile-prefix-map=$root=/build/PS5_EggOfTime"
)

echo "==> Compiling xBRZ $VERSION for PS5 (Zen 2, ABGR8888, 4-thread pool)..." >&2
"$sdk/bin/prospero-clang++" "${CXXFLAGS[@]}" -c "$SRC/xbrz.cpp" -o "$SRC/xbrz.o"
"$sdk/bin/prospero-clang++" "${CXXFLAGS[@]}" -c "$SRC/ps5_xbrz_wrap.cpp" -o "$SRC/ps5_xbrz_wrap.o"
"$sdk/bin/prospero-ar" rcs "$OUT/lib/libxbrz.a" "$SRC/xbrz.o" "$SRC/ps5_xbrz_wrap.o"
"$sdk/bin/prospero-ranlib" "$OUT/lib/libxbrz.a"
cp "$SRC/License.txt" "$OUT/License.txt"
echo "$STAMP" > "$OUT/.ps5-xbrz"
ls -lh "$OUT/lib/libxbrz.a" >&2
echo "$OUT"
