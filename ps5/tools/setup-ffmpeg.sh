#!/usr/bin/env bash
# Cross-compile minimal LGPLv2.1 FFmpeg 8.1.4 static libraries for PlayStation 5 (Zen 2).
# Matches upstream egg-of-time's exact codec/demuxer/parser list (android/build_ffmpeg.sh).
#
#   ps5/tools/setup-ffmpeg.sh      builds into .deps/ffmpeg-ps5/{include,lib} and prints the path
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

VERSION=8.1.4
SHA256=8155bdaf6640bfcec206d543a152832d1737a225eb64edf7d9e4f912f0f04bac
WORK="$root/.deps/ffmpeg-work"
OUT="$root/.deps/ffmpeg-ps5"
TAR="$WORK/ffmpeg-$VERSION.tar.xz"
STAMP="$VERSION-znver2-static-v2"

if [[ -f "$OUT/.ps5-ffmpeg" && $(<"$OUT/.ps5-ffmpeg") == "$STAMP" && -f "$OUT/lib/libavcodec.a" ]]; then
    echo "$OUT"
    exit 0
fi

command -v nasm >/dev/null || { echo "setup-ffmpeg.sh: nasm is required (sudo apt install -y nasm)" >&2; exit 2; }
JOBS=$(nproc 2>/dev/null || echo 4)

mkdir -p "$WORK"
if [[ ! -f "$TAR" ]]; then
    echo "==> Downloading FFmpeg $VERSION..." >&2
    curl -sSLfo "$TAR" "https://ffmpeg.org/releases/ffmpeg-$VERSION.tar.xz"
fi
echo "$SHA256  $TAR" | sha256sum -c - >&2

SRC="$WORK/src-$VERSION"
rm -rf "$SRC" "$OUT"
mkdir -p "$SRC"
tar xf "$TAR" -C "$SRC" --strip-components=1

(
    cd "$SRC"
    echo "==> Configuring FFmpeg $VERSION for PS5 (x86_64 znver2, static)..." >&2
    ./configure \
        --prefix="$OUT" \
        --enable-cross-compile \
        --target-os=freebsd \
        --arch=x86_64 \
        --cpu=znver2 \
        --cc="$sdk/bin/prospero-clang" \
        --cxx="$sdk/bin/prospero-clang++" \
        --host-cc="${HOST_CC:-clang}" \
        --ar="$sdk/bin/prospero-ar" \
        --ranlib="$sdk/bin/prospero-ranlib" \
        --nm="$sdk/bin/prospero-nm" \
        --strip="$sdk/bin/prospero-strip" \
        --x86asmexe="$(command -v nasm)" \
        --extra-cflags="-march=znver2 -O2 -g1 -ffunction-sections -fdata-sections -fno-omit-frame-pointer -fno-stack-protector -fno-plt -femulated-tls -fdenormal-fp-math=ieee -ffile-prefix-map=$vulkan=/build/PS5_Vulkan -ffile-prefix-map=$root=/build/PS5_EggOfTime" \
        --enable-pic \
        --enable-static \
        --disable-shared \
        --disable-programs \
        --disable-doc \
        --disable-debug \
        --disable-autodetect \
        --disable-network \
        --disable-avdevice \
        --disable-avfilter \
        --disable-zlib \
        --disable-bzlib \
        --disable-lzma \
        --disable-iconv \
        --disable-everything \
        --enable-protocol=file \
        --enable-demuxer=mov,matroska,ogg,flac,mp3,wav,aac,hca,pcm_s16le \
        --enable-decoder=h264,hevc,aac,hca,vorbis,opus,flac,mp3float,alac,pcm_u8,pcm_s16le,pcm_s16be,pcm_s24le,pcm_s32le,pcm_f32le,pcm_f64le \
        --enable-parser=h264,hevc,aac,vorbis,opus,flac,mpegaudio \
        >&2 || { tail -50 ffbuild/config.log >&2; exit 1; }

    # FFmpeg keeps its configure line and data folder as strings in the libraries: neutral paths there too (#57)
    sed -i -e "s#$vulkan#/build/PS5_Vulkan#g" -e "s#$root#/build/PS5_EggOfTime#g" config.h
    if grep -F -e "$HOME" -e "$root" config.h >&2; then echo "setup-ffmpeg.sh: config.h still names a local path" >&2; exit 1; fi

    echo "==> Building FFmpeg $VERSION ($JOBS jobs)..." >&2
    make -j"$JOBS" >&2
    make install >&2
    cp COPYING.LGPLv2.1 "$OUT/COPYING.LGPLv2.1"
    grep -E "HAVE_(AVX2|SSE42|PTHREADS|X86ASM|SYSCONF|SYSCTL)" config.h >&2 || true
)

echo "$STAMP" > "$OUT/.ps5-ffmpeg"
ls -lh "$OUT/lib/"*.a >&2
echo "$OUT"
