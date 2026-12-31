#!/usr/bin/env bash
# Package a copyright-clean, self-contained PS5_EggOfTime Builder Kit ZIP.
# Usage: bash ps5/tools/package-builder-kit.sh VERSION
# Contains ZERO ROM data, extracted files, generated game C files, or eboot.bin.
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail

version=${1:?usage: package-builder-kit.sh VERSION}
ps5=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
root=$(dirname "$ps5")
egg=${EGG_OF_TIME_DIR:-$root/../egg-of-time}
vulkan=${PS5_VULKAN_DIR:-$root/../PS5_Vulkan}
sdk="$vulkan/.deps/native/ps5-payload-sdk"
radv="$vulkan/.deps/native/radv-release"
game_build="$root/build/game"
ffmpeg="${FFMPEG_DIR:-$root/.deps/ffmpeg-ps5}"
xbrz="${XBRZ_DIR:-$root/.deps/xbrz-ps5}"

kit_name="PS5_EggOfTime-BuilderKit-Linux-v${version}"
stage="$root/build/kit-stage/$kit_name"
out_zip="$root/dist/${kit_name}.zip"

for req in \
    "$egg/tools/dsd/dsd" \
    "$egg/tools/recomp/recomp.py" \
    "$egg/config" \
    "$radv/lib/libvulkan_radeon.ps5.a" \
    "$vulkan/runtime/libc.prx" \
    "$vulkan/build/host/ps5-native-tool" \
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
    "$ps5/sce_sys/pic1.dds"; do
    [[ -e $req ]] || { echo "missing required input: $req" >&2; exit 2; }
done

rm -rf "$stage" "$out_zip"
mkdir -p \
    "$stage/tools/dsd" \
    "$stage/tools/recomp" \
    "$stage/include/runtime/third_party" \
    "$stage/prebuilt/runtime" \
    "$stage/prebuilt/ffmpeg" \
    "$stage/ps5/tools" \
    "$stage/ps5/stubs" \
    "$stage/ps5/sce_sys" \
    "$stage/toolchain/vulkan/tools" \
    "$stage/toolchain/vulkan/tooling/psbc" \
    "$stage/toolchain/vulkan/vendor/ps5/sdk/stubs" \
    "$stage/toolchain/vulkan/build/host" \
    "$stage/toolchain/vulkan/runtime" \
    "$stage/toolchain/vulkan/.deps/native/radv-release/lib" \
    "$stage/licenses" \
    "$stage/res"

# 1. Recompiler tools & game metadata configs (zero ROM bytes)
cp "$egg/tools/dsd/dsd" "$stage/tools/dsd/dsd"
cp "$egg"/tools/recomp/*.py "$egg"/tools/recomp/*.txt "$stage/tools/recomp/"
cp -a "$egg/config" "$stage/config"
cp -a "$egg/res/mods" "$stage/res/mods"

# 2. Runtime headers (needed to compile gen/*.c)
cp "$egg"/runtime/*.h "$stage/include/runtime/"
cp "$egg"/runtime/third_party/*.h "$stage/include/runtime/third_party/" 2>/dev/null || true

# 3. Non-copyrighted prebuilt runtime objects & libraries (verified zero gen/ dependency)
cp "$game_build"/CMakeFiles/eggoftime.dir/runtime/*.o "$stage/prebuilt/runtime/"
rm -f "$stage/prebuilt/runtime/media_stubs.c.o"
for req_obj in movie.c.o music.c.o sound_mod.c.o display.c.o; do
    [[ -f "$stage/prebuilt/runtime/$req_obj" ]] || { echo "missing runtime object: $req_obj" >&2; exit 2; }
done
cp "$game_build/libps5_platform.a" "$stage/prebuilt/"
cp "$game_build/_deps/sdl3-build/libSDL3.a" "$stage/prebuilt/"
cp "$game_build/librl_achievements.a" "$stage/prebuilt/"
cp "$xbrz/lib/libxbrz.a" "$stage/prebuilt/"
cp "$ffmpeg/lib/libavformat.a" "$ffmpeg/lib/libavcodec.a" "$ffmpeg/lib/libswscale.a" \
   "$ffmpeg/lib/libswresample.a" "$ffmpeg/lib/libavutil.a" "$stage/prebuilt/ffmpeg/"

# 4. PS5_EggOfTime link tools, stubs & original metadata/icon
cp "$ps5/tools/link-title.sh" "$ps5/tools/cc-init-array.sh" "$stage/ps5/tools/"
cp "$ps5/stubs/libSceMouse_stub.c" "$stage/ps5/stubs/"
cp "$ps5/sce_sys/param.json" "$ps5/sce_sys/icon0.png" "$stage/ps5/sce_sys/"
cp "$ps5/tools/light_tagger.html" "$root/docs/LIGHTS.md" "$stage/"
cp "$ps5/lights.txt" "$stage/ps5/lights.txt"
grep -q "^tile " "$stage/ps5/lights.txt" || { echo "lights.txt has no light tags" >&2; exit 2; }
for f in pic0.dds pic1.dds; do [ -f "$ps5/sce_sys/$f" ] && cp "$ps5/sce_sys/$f" "$stage/ps5/sce_sys/"; done

# 5. Minimal PS5_Vulkan + RADV + SDK subset needed to compile gen/*.c and sign eboot.bin
cp "$vulkan/LICENSE" "$stage/toolchain/vulkan/"
cp "$vulkan/tools/radv-link.sh" "$stage/toolchain/vulkan/tools/"
cp "$vulkan/tooling/prospero-clang18" "$stage/toolchain/vulkan/tooling/"
cp -a "$vulkan/tooling/native" "$stage/toolchain/vulkan/tooling/native"
cp "$vulkan/tooling/psbc/ps5-pie-unwind.ld" "$stage/toolchain/vulkan/tooling/psbc/"
cp "$vulkan/vendor/ps5/sdk/stubs/agc_canary_link_stub.c" \
   "$vulkan/vendor/ps5/sdk/stubs/agc_driver_canary_link_stub.c" \
   "$stage/toolchain/vulkan/vendor/ps5/sdk/stubs/"
cp "$vulkan/build/host/ps5-native-tool" "$stage/toolchain/vulkan/build/host/"
cp "$vulkan/runtime/libc.prx" "$vulkan/runtime/libc.prx.sha256" "$stage/toolchain/vulkan/runtime/"
cp "$radv/lib/libvulkan_radeon.ps5.a" "$stage/toolchain/vulkan/.deps/native/radv-release/lib/"
cp "$radv/PROVENANCE.txt" "$stage/toolchain/vulkan/.deps/native/radv-release/"
[[ -d $radv/include ]] && cp -a "$radv/include" "$stage/toolchain/vulkan/.deps/native/radv-release/include"
cp -a "$sdk" "$stage/toolchain/sdk"
python3 - "$stage/toolchain/sdk/bin/prospero-lld" <<'LLDPY'
import sys
from pathlib import Path
p = Path(sys.argv[1])
s = p.read_text(encoding="utf-8")
old_line = "     -m elf_x86_64 $PIE $LDSCRIPT --eh-frame-hdr \\"
new_line = '     -m elf_x86_64 ${PIE:+"$PIE"} ${LDSCRIPT:+"$LDSCRIPT"} --eh-frame-hdr \\'
if new_line not in s:
    assert old_line in s, "prospero-lld line 61 anchor not found"
    p.write_text(s.replace(old_line, new_line, 1), encoding="utf-8", newline="\n")
LLDPY

# RADV's archive comes from PS5_Vulkan with this PC's build paths in its debug information: blank them in the staged copy
python3 "$ps5/tools/kit-paths.py" scrub "$stage"

# 6. Licenses & Provenance (GPL-3.0 / MIT / Zlib / OFL compliance)
cp "$root"/licenses/* "$stage/licenses/"
cp "$root/LICENSE" "$root/LICENSING.md" "$stage/"

provenance="$radv/PROVENANCE.txt"
cat > "$stage/SOURCE.txt" <<SOURCE
Egg of Time for PlayStation 5 (PPSA99395) - Builder Kit v${version}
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
- xBRZ 1.9 (GPL-3.0, Zenju - 4x pixel-art upscaler for PS5):
  https://sourceforge.net/projects/xbrz/
- FFmpeg 8.1.4 (LGPL-2.1-or-later, minimal Zen 2 static build for cutscenes/audio):
  https://ffmpeg.org/
- SDL3 (Zlib, with PS5 drivers from PS5_DevilutionX):
  https://github.com/libsdl-org/SDL
  tag: $(sed -n 's/^tag=//p' "$ps5/tools/setup-sdl.sh")
- PS5_DevilutionX (MIT / Zlib / GPL-3.0):
  https://github.com/griches/PS5_DevilutionX
- PS5_Mesa / RADV (MIT):
  https://github.com/mihawk-99/PS5_Mesa
  revision: $(sed -n 's/^revision: //p' "$provenance" 2>/dev/null || echo "unknown")
- PS5_Vulkan (GPL-3.0-or-later):
  https://github.com/mihawk-99/PS5_Vulkan
  commit: $(git -C "$vulkan" rev-parse HEAD)
- PS5_PayloadSDK (GPL-3.0-or-later):
  https://github.com/mihawk-99/PS5_PayloadSDK
  sdk: $(sed -n 's/^sdk: //p' "$provenance" 2>/dev/null || echo "unknown")
SOURCE

# 7. User-facing build.sh (Linux & WSL2)
cat > "$stage/build.sh" <<'BUILDSH'
#!/usr/bin/env bash
# PS5_EggOfTime Builder Kit - compile & sign your own PPSA99395 folder from your CT.nds ROM.
# Usage: bash build.sh [/path/to/CT.nds] [--allow-unknown-rom]
set -euo pipefail

KIT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
VULKAN="$KIT/toolchain/vulkan"
SDK="$KIT/toolchain/sdk"

ROM=""
ALLOW_UNKNOWN=0
for arg in "$@"; do
    case "$arg" in
        --allow-unknown-rom) ALLOW_UNKNOWN=1 ;;
        -h|--help)
            echo "Usage: bash build.sh [/path/to/CT.nds] [--allow-unknown-rom]"
            exit 0
            ;;
        *) ROM="$arg" ;;
    esac
done

if [ -z "$ROM" ]; then
    for cand in "$KIT/CT.nds" "$KIT/rom/CT.nds" "$PWD/CT.nds"; do
        if [ -f "$cand" ]; then
            ROM="$cand"
            break
        fi
    done
fi
if [ -z "$ROM" ] || [ ! -f "$ROM" ]; then
    echo "ERROR: Chrono Trigger DS ROM not found." >&2
    echo "Place CT.nds in this folder or run: bash build.sh /path/to/CT.nds" >&2
    exit 1
fi
ROM=$(readlink -f "$ROM")

# Restore execute bits in case the archive was extracted via Windows Explorer
chmod +x "$KIT/build.sh" "$KIT/tools/dsd/dsd" "$KIT/ps5/tools/link-title.sh" "$KIT/ps5/tools/cc-init-array.sh" "$VULKAN/tooling/prospero-clang18" "$VULKAN/build/host/ps5-native-tool" "$SDK"/bin/* 2>/dev/null || true

# Host dependency pre-flight check
CLANG=${PS5_CLANG:-$(command -v clang || command -v clang-18 || true)}
LLD=$(command -v ld.lld || command -v ld.lld-18 || true)
if [ -z "$CLANG" ] || [ -z "$LLD" ] || ! command -v python3 >/dev/null 2>&1; then
    echo "ERROR: Missing required host tools (need clang, lld, llvm, python3)." >&2
    echo "On Ubuntu / WSL2, install them once with:" >&2
    echo "  sudo apt update && sudo apt install -y clang lld llvm python3" >&2
    exit 1
fi
BUILTINS="$("$CLANG" --print-resource-dir)/lib/linux/libclang_rt.builtins-x86_64.a"
if [ ! -f "$BUILTINS" ]; then
    echo "ERROR: Missing Clang runtime builtins ($BUILTINS)." >&2
    echo "Install the matching libclang-rt dev package or: sudo apt install -y clang lld llvm" >&2
    exit 1
fi
export PS5_CLANG="$CLANG"
export PS5_PAYLOAD_SDK="$SDK"
LLVM_BINDIR=$("$SDK/bin/prospero-llvm-config" --bindir 2>/dev/null || true)
if [ -z "$LLVM_BINDIR" ] || [ ! -x "$LLVM_BINDIR/ld.lld" ] || [ ! -x "$LLVM_BINDIR/llvm-nm" ]; then
    echo "ERROR: Missing matching LLVM/LLD tools in ${LLVM_BINDIR:-<unknown>} (need ld.lld and llvm-nm matching $CLANG)." >&2
    echo "On Ubuntu / WSL2, install them once with:" >&2
    echo "  sudo apt update && sudo apt install -y clang lld llvm python3" >&2
    exit 1
fi

# Verify ROM SHA-1 against official supported dumps (USA YQUE, Europe YQUP, Japan YQUJ)
ROM_SHA1=$(sha1sum "$ROM" | awk '{print $1}')
case "$ROM_SHA1" in
    11f9e8204e484eab42181b210c9f214584be75bf) REGION_NAME="USA (YQUE)" ;;
    a6c69d789a6f2e31b27fba950423bea3c2f30a37) REGION_NAME="Europe (YQUP)" ;;
    afc91a3f1f6c1bd02845b76416239e4dabfae19f) REGION_NAME="Japan (YQUJ)" ;;
    *)
        if [ "$ALLOW_UNKNOWN" -eq 1 ]; then
            REGION_NAME="Custom/Patched (SHA-1 $ROM_SHA1)"
        else
            echo "ERROR: Unrecognized ROM SHA-1: $ROM_SHA1" >&2
            echo "Expected an unmodified Chrono Trigger DS dump (USA, Europe, or Japan)." >&2
            echo "Re-run with --allow-unknown-rom only if you know your ROM is compatible." >&2
            exit 1
        fi
        ;;
esac
echo "==> Verified ROM: $ROM [$REGION_NAME]"

WORK="$KIT/work"
rm -rf "$WORK"
mkdir -p "$KIT/build" "$WORK/extract" "$WORK/gen" "$WORK/obj" "$WORK/link"

echo "==> [1/4] Extracting ARM9 binaries & overlays with dsd..."
"$KIT/tools/dsd/dsd" rom extract --rom "$ROM" --output-path "$WORK/extract" >/dev/null

echo "==> [2/4] Recompiling game modules to C11..."
python3 -I "$KIT/tools/recomp/recomp.py" "$KIT" "$WORK/gen" --no-comments --extract "$WORK/extract"

echo "==> [3/4] Compiling recompiled C11 modules for PS5 (Zen 2)..."
cat > "$WORK/compile_one.sh" <<'COMP'
#!/usr/bin/env bash
set -euo pipefail
src="$1"
base=$(basename "$src")
CFLAGS=(
    -DEGG_PS5=1 -DEGG_MEDIA=1 -DEGG_SINGLE_SCREEN=1 -DRT_GAME_LIB -D_longjmp=longjmp -D_setjmp=setjmp
    -DNDEBUG -std=c11 -fPIC -g1 -ffunction-sections -fdata-sections -fno-omit-frame-pointer
    -march=znver2 -O1 -w -fwrapv
    "-I$KIT/include/runtime" "-I$WORK/gen"
    -isystem "$VULKAN/.deps/native/radv-release/include"
)
exec sh "$KIT/ps5/tools/cc-init-array.sh" "$SDK/bin/prospero-clang" "${CFLAGS[@]}" -c "$src" -o "$WORK/obj/${base}.o"
COMP
chmod +x "$WORK/compile_one.sh"
export KIT SDK VULKAN WORK
find "$WORK/gen" -maxdepth 1 -name '*.c' -print0 | sort -z | xargs -0 -P "$(nproc)" -n 1 "$WORK/compile_one.sh"

echo "==> [4/4] Linking & signing PS5 eboot.bin (PPSA99395)..."
GEN_OBJS=()
while IFS= read -r f; do GEN_OBJS+=("$f"); done < <(find "$WORK/obj" -maxdepth 1 -name '*.o' | sort)
RT_OBJS=()
while IFS= read -r f; do RT_OBJS+=("$f"); done < <(find "$KIT/prebuilt/runtime" -maxdepth 1 -name '*.o' | sort)

LINK_ARGS=(
    --whole-archive "$KIT/prebuilt/libps5_platform.a" --no-whole-archive
    "${GEN_OBJS[@]}" "${RT_OBJS[@]}"
    "$KIT/prebuilt/libSDL3.a" "$KIT/prebuilt/librl_achievements.a" "$KIT/prebuilt/libxbrz.a"
    "$KIT/prebuilt/ffmpeg/libavformat.a" "$KIT/prebuilt/ffmpeg/libavcodec.a"
    "$KIT/prebuilt/ffmpeg/libswscale.a" "$KIT/prebuilt/ffmpeg/libswresample.a"
    "$KIT/prebuilt/ffmpeg/libavutil.a"
)
bash "$KIT/ps5/tools/link-title.sh" "$WORK/link" "$VULKAN" "$SDK" "${LINK_ARGS[@]}"

APP="$KIT/dist/PPSA99395"
mkdir -p "$APP/rom"
cp -f "$ROM" "$APP/rom/CT.nds"
cp -rn "$KIT/res/mods" "$APP/" 2>/dev/null || true
cp -f "$KIT/SOURCE.txt" "$APP/SOURCE.txt"

echo ""
echo "================================================================"
echo "SUCCESS! Ready-to-install PS5 folder created at:"
echo "  $APP"
echo ""
echo "Next steps:"
echo "  1. Upload the PPSA99395 folder to /data/homebrew/PPSA99395/ on your PS5"
echo "     (using PS5Upload File Explorer or FTP - not Stream & Install)."
echo "  2. Mount with ShadowMountPlus and launch Egg of Time."
echo "  3. Saves, states, settings & logs are written to /data/eggoftime/."
echo "================================================================"
BUILDSH
chmod +x "$stage/build.sh"
bash -n "$stage/build.sh"

# 8. Windows drag-and-drop wrapper build.cmd (invokes WSL2 Ubuntu)
cat > "$stage/build.cmd" <<'BUILDCMD'
@echo off
setlocal
set "ROM=%~1"
if "%ROM%"=="" (
    if exist "%~dp0CT.nds" set "ROM=%~dp0CT.nds"
)
if "%ROM%"=="" (
    echo Place CT.nds in this folder and double-click build.cmd.
    echo.
    pause
    exit /b 1
)
echo Launching WSL2 to build Egg of Time for PS5 (PPSA99395)...
echo.
for %%I in ("%~dp0.") do set "KIT_DIR_WIN=%%~fI"
set "ROM_WIN=%ROM%"
set "WSLENV=KIT_DIR_WIN/p:ROM_WIN/p"
wsl -e bash -lc "set -efu; IFS=; cd -- ${KIT_DIR_WIN:?}; exec bash build.sh ${ROM_WIN:?}"
set "RC=%ERRORLEVEL%"
echo.
if %RC% EQU 0 (
    echo Build complete! Upload dist\PPSA99395 to /data/homebrew/PPSA99395/ on your PS5.
) else (
    echo Build failed with exit code %RC%.
    echo If tools are missing in WSL2 Ubuntu, run:
    echo   sudo apt update ^&^& sudo apt install -y clang lld llvm python3
)
pause
exit /b %RC%
BUILDCMD
python3 -c 'import pathlib,sys; p=pathlib.Path(sys.argv[1]); p.write_bytes(p.read_bytes().replace(b"\r\n",b"\n").replace(b"\n",b"\r\n"))' "$stage/build.cmd"

# 9. Strict copyright & cleanliness audit before zipping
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
print("Audit passed: zero ROMs, generated game C files, or binaries in kit.")
AUDITPY

# No path or user name of this PC may leave with the kit: stop here if one is left (#57)
python3 "$ps5/tools/kit-paths.py" check "$stage"

# 10. Create ZIP using Python zipfile (no external zip package required)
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
