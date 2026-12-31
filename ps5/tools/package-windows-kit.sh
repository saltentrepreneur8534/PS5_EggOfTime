#!/usr/bin/env bash
# Package a zero-install, portable Windows (x64) clean-room PS5_EggOfTime Builder Kit ZIP.
# End users need NO WSL2, NO Ubuntu, NO Python, NO Clang, and NO Admin rights.
# Usage: bash ps5/tools/package-windows-kit.sh VERSION
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail

version=${1:?usage: package-windows-kit.sh VERSION}
ps5=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
root=$(dirname "$ps5")
egg=${EGG_OF_TIME_DIR:-$root/../egg-of-time}
vulkan=${PS5_VULKAN_DIR:-$root/../PS5_Vulkan}
sdk="$vulkan/.deps/native/ps5-payload-sdk"
radv="$vulkan/.deps/native/radv-release"
game_build="$root/build/game"
ffmpeg="${FFMPEG_DIR:-$root/.deps/ffmpeg-ps5}"
xbrz="${XBRZ_DIR:-$root/.deps/xbrz-ps5}"
win="$root/.deps/win-tools"
clang_host=${PS5_CLANG:-$(command -v clang || command -v clang-18)}
builtins="$("$clang_host" --print-resource-dir)/lib/linux/libclang_rt.builtins-x86_64.a"

kit_name="PS5_EggOfTime-BuilderKit-Windows-v${version}"
stage="$root/build/kit-stage/$kit_name"
out_zip="$root/dist/${kit_name}.zip"

for req in \
    "$win/dsd.exe" \
    "$win/ps5-native-tool.exe" \
    "$win/python/python.exe" \
    "$win/python/vcruntime140.dll" \
    "$win/llvm/bin/clang-18.exe" \
    "$win/llvm/bin/ld.lld.exe" \
    "$win/llvm/bin/llvm-nm.exe" \
    "$builtins" \
    "$egg/tools/recomp/recomp.py" \
    "$egg/config" \
    "$radv/lib/libvulkan_radeon.ps5.a" \
    "$vulkan/runtime/libc.prx" \
    "$vulkan/runtime/libc.prx.sha256" \
    "$game_build/link/obj/app_crt.o" \
    "$game_build/link/stubs/libSceAgc.so" \
    "$game_build/link/stubs/libSceAgcDriver.so" \
    "$game_build/link/stubs/libSceMouse.so" \
    "$game_build/libps5_platform.a" \
    "$game_build/_deps/sdl3-build/libSDL3.a" \
    "$game_build/librl_achievements.a" \
    "$ffmpeg/lib/libavformat.a" \
    "$ffmpeg/lib/libavcodec.a" \
    "$ffmpeg/lib/libswscale.a" \
    "$ffmpeg/lib/libswresample.a" \
    "$ffmpeg/lib/libavutil.a" \
    "$xbrz/lib/libxbrz.a" \
    "$ps5/sce_sys/icon0.png" \
    "$ps5/sce_sys/pic0.dds" \
    "$ps5/sce_sys/pic1.dds" \
    "$ps5/tools/build-win.py"; do
    [[ -e $req ]] || { echo "missing required input: $req" >&2; exit 2; }
done

rm -rf "$stage" "$out_zip"
mkdir -p \
    "$stage/tools/dsd" \
    "$stage/tools/recomp" \
    "$stage/include/runtime/third_party" \
    "$stage/prebuilt/runtime" \
    "$stage/prebuilt/ffmpeg" \
    "$stage/prebuilt/stubs" \
    "$stage/ps5/sce_sys" \
    "$stage/toolchain/vulkan/tooling/psbc" \
    "$stage/toolchain/vulkan/tooling/native" \
    "$stage/toolchain/vulkan/build/host" \
    "$stage/toolchain/vulkan/runtime" \
    "$stage/toolchain/vulkan/.deps/native/radv-release/lib" \
    "$stage/toolchain/sdk/target" \
    "$stage/licenses" \
    "$stage/res"

# 1. Recompiler tools & game metadata configs (zero ROM bytes)
cp "$win/dsd.exe" "$stage/tools/dsd/dsd.exe"
cp "$win/python/vcruntime140.dll" "$stage/tools/dsd/vcruntime140.dll"
[[ -f "$win/python/vcruntime140_1.dll" ]] && cp "$win/python/vcruntime140_1.dll" "$stage/tools/dsd/vcruntime140_1.dll"
cp "$egg"/tools/recomp/*.py "$egg"/tools/recomp/*.txt "$stage/tools/recomp/"
cp -a "$egg/config" "$stage/config"
cp -a "$egg/res/mods" "$stage/res/mods"

# 2. Runtime headers (needed to compile gen/*.c)
cp "$egg"/runtime/*.h "$stage/include/runtime/"
cp "$egg"/runtime/third_party/*.h "$stage/include/runtime/third_party/" 2>/dev/null || true

# 3. Non-copyrighted prebuilt runtime objects, CRT, stubs & libraries (verified zero gen/ dep)
cp "$game_build"/CMakeFiles/eggoftime.dir/runtime/*.o "$stage/prebuilt/runtime/"
rm -f "$stage/prebuilt/runtime/media_stubs.c.o"
for req_obj in movie.c.o music.c.o sound_mod.c.o display.c.o local_achievements.c.o; do
    [[ -f "$stage/prebuilt/runtime/$req_obj" ]] || { echo "missing runtime object: $req_obj" >&2; exit 2; }
done
cp "$game_build/link/obj/app_crt.o" "$stage/prebuilt/app_crt.o"
cp "$game_build/link/stubs/libSceAgc.so" \
   "$game_build/link/stubs/libSceAgcDriver.so" \
   "$game_build/link/stubs/libSceMouse.so" \
   "$stage/prebuilt/stubs/"
cp "$builtins" "$stage/prebuilt/libclang_rt.builtins-x86_64.a"
cp "$game_build/libps5_platform.a" "$stage/prebuilt/"
cp "$game_build/_deps/sdl3-build/libSDL3.a" "$stage/prebuilt/"
cp "$game_build/librl_achievements.a" "$stage/prebuilt/"
cp "$xbrz/lib/libxbrz.a" "$stage/prebuilt/"
cp "$ffmpeg/lib/libavformat.a" "$ffmpeg/lib/libavcodec.a" "$ffmpeg/lib/libswscale.a" \
   "$ffmpeg/lib/libswresample.a" "$ffmpeg/lib/libavutil.a" "$stage/prebuilt/ffmpeg/"

# 4. PS5 metadata & dashboard art
cp "$ps5/sce_sys/param.json" "$ps5/sce_sys/icon0.png" "$stage/ps5/sce_sys/"
cp "$ps5/tools/light_tagger.html" "$root/docs/LIGHTS.md" "$stage/"
cp "$ps5/lights.txt" "$stage/ps5/lights.txt"
grep -q "^tile " "$stage/ps5/lights.txt" || { echo "lights.txt has no light tags" >&2; exit 2; }
for f in pic0.dds pic1.dds; do
    [[ -f "$ps5/sce_sys/$f" ]] && cp "$ps5/sce_sys/$f" "$stage/ps5/sce_sys/"
done

# 5. Portable Windows toolchain (Python 3.13.13 + LLVM 18.1.8 + ps5-native-tool.exe)
cp -a "$win/python" "$stage/toolchain/python"
cp -a "$win/llvm" "$stage/toolchain/llvm"
cp "$win/ps5-native-tool.exe" "$stage/toolchain/vulkan/build/host/ps5-native-tool.exe"

# 6. Minimal PS5_Vulkan + RADV + SDK target files (headers, libs, linker scripts)
cp "$vulkan/LICENSE" "$stage/toolchain/vulkan/"
cp "$vulkan/tooling/psbc/ps5-pie-unwind.ld" "$stage/toolchain/vulkan/tooling/psbc/"
cp "$vulkan/tooling/native/ps5-pie.ld" "$vulkan/tooling/native/app-symbols.map" \
   "$stage/toolchain/vulkan/tooling/native/"
cp "$vulkan/runtime/libc.prx" "$vulkan/runtime/libc.prx.sha256" "$stage/toolchain/vulkan/runtime/"
cp "$radv/lib/libvulkan_radeon.ps5.a" "$stage/toolchain/vulkan/.deps/native/radv-release/lib/"
cp "$radv/PROVENANCE.txt" "$stage/toolchain/vulkan/.deps/native/radv-release/"
[[ -d $radv/include ]] && cp -a "$radv/include" "$stage/toolchain/vulkan/.deps/native/radv-release/include"
cp -a "$sdk/target/include" "$stage/toolchain/sdk/target/include"
cp -a "$sdk/target/lib" "$stage/toolchain/sdk/target/lib"

# RADV's archive comes from PS5_Vulkan with this PC's build paths in its debug information: blank them in the staged copy
python3 "$ps5/tools/kit-paths.py" scrub "$stage"

# 7. Licenses & Provenance
cp "$root"/licenses/* "$stage/licenses/"
cp "$root/LICENSE" "$root/LICENSING.md" "$stage/"
[[ -f "$win/llvm/LICENSE.TXT" ]] && cp "$win/llvm/LICENSE.TXT" "$stage/licenses/LLVM-Apache-2.0.txt"

provenance="$radv/PROVENANCE.txt"
cat > "$stage/SOURCE.txt" <<SOURCE
Egg of Time for PlayStation 5 (PPSA99395) - Portable Windows Builder Kit v${version}
Unofficial fan port, offered free of charge for non-commercial homebrew use.
Not affiliated with Square Enix, Nintendo, Sony Interactive Entertainment, or power-pudu.

No copyrighted ROMs, extracted game data, generated game code, or eboot.bin are included.
End users supply their own legally dumped Chrono Trigger DS ROM to build PPSA99395 locally.

Source Provenance:
- PS5_EggOfTime (GPL-3.0-or-later):
  https://github.com/saltentrepreneur8534/PS5_EggOfTime
- Egg of Time (MIT, with ps5/patches/egg-of-time.patch):
  https://github.com/power-pudu/egg-of-time
  commit: $(git -C "$egg" rev-parse HEAD)
- xBRZ 1.9 (GPL-3.0, Zenju):
  https://sourceforge.net/projects/xbrz/
- FFmpeg 8.1.4 (LGPL-2.1-or-later):
  https://ffmpeg.org/
- SDL3 (Zlib, with PS5 drivers from PS5_DevilutionX):
  https://github.com/libsdl-org/SDL
  tag: $(sed -n 's/^tag=//p' "$ps5/tools/setup-sdl.sh")
- PS5_Mesa / RADV (MIT):
  https://github.com/mihawk-99/PS5_Mesa
  revision: $(sed -n 's/^revision: //p' "$provenance" 2>/dev/null || echo "unknown")
- PS5_Vulkan (GPL-3.0-or-later):
  https://github.com/mihawk-99/PS5_Vulkan
  commit: $(git -C "$vulkan" rev-parse HEAD)
- PS5_PayloadSDK (GPL-3.0-or-later):
  https://github.com/mihawk-99/PS5_PayloadSDK
  sdk: $(sed -n 's/^sdk: //p' "$provenance" 2>/dev/null || echo "unknown")
- Bundled Portable Windows Host Tools:
  dsd 0.12.1 (MIT), Python 3.13.13 embeddable (PSF License),
  LLVM/Clang/LLD 18.1.8 via llvm-mingw 20240619 (Apache-2.0 with LLVM Exception / ISC / MinGW-w64 winpthreads)
SOURCE

# 8. User-facing build.py and zero-WSL2 build.cmd
cp "$ps5/tools/build-win.py" "$stage/build.py"
cat > "$stage/build.cmd" <<'BUILDCMD'
@echo off
setlocal
"%~dp0toolchain\python\python.exe" -I "%~dp0build.py" %*
set "RC=%ERRORLEVEL%"
echo.
if not defined EGG_NO_PAUSE pause
exit /b %RC%
BUILDCMD
python3 -c 'import pathlib,sys; p=pathlib.Path(sys.argv[1]); p.write_bytes(p.read_bytes().replace(b"\r\n",b"\n").replace(b"\n",b"\r\n"))' "$stage/build.cmd"

# 9. Strict copyright & cleanliness audit
python3 - "$stage" <<'AUDITPY'
import fnmatch, sys
from pathlib import Path

stage = Path(sys.argv[1])
bad_names = ("*.nds", "*.sav", "*.sav-*", "*.state", "*.resume", "eboot.bin", "eboot.elf*", "last-title.elf", "main_00.c*", "dispatch.c*",
             "*.elc", "lights_def*", "tag.py", "lights.before*", "*.bmp")
bad_dirs = {"extract", "gen", "pc-capture", "light_captures"}
leaks = []
for path in stage.rglob("*"):
    name = path.name.lower()
    if path.is_dir() and name in bad_dirs:
        leaks.append(str(path))
    elif any(fnmatch.fnmatch(name, pat) for pat in bad_names):
        leaks.append(str(path))
if leaks:
    print("ABORT: forbidden files detected in kit staging directory:", file=sys.stderr)
    for item in leaks:
        print(item, file=sys.stderr)
    sys.exit(1)
print("Audit passed: zero ROMs, generated game C files, or binaries in Windows kit.")
AUDITPY

# No path or user name of this PC may leave with the kit: stop here if one is left (#57)
python3 "$ps5/tools/kit-paths.py" check "$stage"

# 10. Create ZIP
mkdir -p "$root/dist"
python3 - "$stage" "$out_zip" <<'PY'
import sys, zipfile
from pathlib import Path

stage = Path(sys.argv[1])
out_zip = Path(sys.argv[2])
base = stage.parent

with zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
    for path in sorted(stage.rglob("*")):
        if path.is_dir():
            continue
        arcname = path.relative_to(base).as_posix()
        zf.write(path, arcname)

print(f"Wrote {out_zip} ({out_zip.stat().st_size / (1024*1024):.1f} MiB)")
PY
sha256sum "$out_zip"
