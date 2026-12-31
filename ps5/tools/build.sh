#!/usr/bin/env bash
set -euo pipefail

ps5=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
root=$(dirname "$ps5")
egg=$(cd -- "${EGG_SRC_DIR:-$root/../egg-of-time}" && pwd)
vulkan=$(cd -- "${PS5_VULKAN_DIR:-$root/../PS5_Vulkan}" && pwd)
sdl=$(bash "$ps5/tools/setup-sdl.sh")
ffmpeg=$(bash "$ps5/tools/setup-ffmpeg.sh")
xbrz=$(bash "$ps5/tools/setup-xbrz.sh")
if [[ -f "$vulkan/.deps/native/ps5-payload-sdk/toolchain/prospero.cmake" ]]; then
    sdk="$vulkan/.deps/native/ps5-payload-sdk"
else
    sdk=$(bash "$ps5/tools/setup-sdk.sh")
fi
build=${PS5_BUILD_DIR:-$root/build/game}
ninja=$(command -v ninja)
python3_bin=$(command -v python3)
export PS5_CLANG=${PS5_CLANG:-$(command -v clang)}

if [[ ! -f $build/build.ninja ]] || ! grep -q "^EGG_MEDIA:BOOL=ON$" "$build/CMakeCache.txt" 2>/dev/null || ! grep -q "^XBRZ_DIR:" "$build/CMakeCache.txt" 2>/dev/null; then
    mkdir -p "$build"
    cmake -S "$egg" -B "$build" -G Ninja -DCMAKE_MAKE_PROGRAM="$ninja" \
        -DCMAKE_TOOLCHAIN_FILE="$sdk/toolchain/prospero.cmake" \
        -DCMAKE_PROJECT_EggOfTime_INCLUDE="$ps5/cmake/ps5-game.cmake" \
        -DPS5_PORT_DIR="$root" -DPS5_VULKAN_DIR="$vulkan" -DSDL_DIR="$sdl" \
        -DFFMPEG_DIR="$ffmpeg" -DXBRZ_DIR="$xbrz" -DPS5_PAYLOAD_SDK="$sdk" -DPython3_EXECUTABLE="$python3_bin" \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_VERBOSE_MAKEFILE=OFF > "$build/configure.log" 2>&1 \
        || { tail -60 "$build/configure.log" >&2; exit 1; }
fi
"$ninja" -C "$build" "${@:-eggoftime}"

# The light map is no input of the link, so a change to it alone links nothing: bring the title folder up to date each time
title_id=$("$python3_bin" -c 'import json,sys; print(json.load(open(sys.argv[1]))["titleId"])' "$ps5/sce_sys/param.json")
app="${PS5_DIST_DIR:-$root/dist}/$title_id"
if [[ -d $app ]]; then
    cmp -s "$ps5/lights.txt" "$app/lights.txt" || cp "$ps5/lights.txt" "$app/lights.txt"
fi
