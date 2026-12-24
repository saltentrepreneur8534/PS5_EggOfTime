# Changelog

All notable changes to **PS5_EggOfTime** (`PPSA99395`) are documented in this file.

## [v0.3.0] — 2026-12-24

### Added
* **Multi-threaded Zen 2 `xBRZ 4x` real-time upscaling:** Integrated Zenju's **xBRZ 1.9** (`libxbrz.a`) with a 4-thread `pthread` pool, `ABGR8888` channel order, alpha-aware blending on sprite/UI layers (with empty-row fast-skip), and opaque `0xFF` alpha preservation. Added **`xBRZ 4x`** to **System Settings → Graphics filter** (default on fresh installs) and upgraded the single-screen world map to 4× xBRZ.
* **FFmpeg 8.1.4 media playback (`EGG_MEDIA=ON`):** Cross-compiled minimal LGPLv2.1 static Zen 2 libraries (`libavformat`, `libavcodec`, `libavutil`, `libswscale`, `libswresample`) with `nasm` x86-64 AVX2/SSE SIMD and 6-thread video decoding. Unlocks 1080p/4K H.264 & H.265 MP4 replacement cutscenes (`/data/eggoftime/mods/cutscenes/`), Steam 1080p HD cutscenes/audio, and custom music/SFX mods (`/data/eggoftime/mods/music/` & `sounds/`).
* **PS5 Steam auto-connect folder:** Pre-creates `/data/eggoftime/steam/` on startup and automatically connects `resources.bin` + `001.dat`–`008.dat` when present.
* **Complete license bundling:** Added `FFmpeg-LGPL-2.1.txt` and `xBRZ-License.txt` to the repository, Builder Kit, and built `dist/PPSA99395/licenses/`.

### Fixed
* **PS5 "Connect Steam version" crash:** Replaced the unsupported desktop `SDL_ShowOpenFolderDialog()` call under `#ifdef EGG_PS5` with a direct scan of `/data/eggoftime/steam/` and updated the in-game menu labels and status toasts for PS5.
* **Clean-room kit hygiene:** Guarded `package-builder-kit.sh` against stale `media_stubs.c.o` objects and removed separate `patches/` staging so everything ships in one all-in-one Builder Kit.

### Verification
* **Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-v0.3.0.zip` (`103.4 MiB`)
* **SHA-256:** `4ece7bda3666d541ef57b65552beee0cf7744398ac561bae223536a28f70fbe0`

---

## [v0.2.0] — 2026-12-24

### Added
* **4× Scale2x single-screen world map upscaling:** Implemented chained two-pass `scale2x` upscaling in the runtime renderer (`runtime/display.c`) to eliminate blurriness on the world map in single-screen mode.
* **4K PS5 dashboard artwork:** Added `3840×2160` BC7 `pic0.dds` and `pic1.dds` background screens alongside an updated logo-free `512×512` `icon0.png`.
* **Upgrading & mount-lock documentation:** Added clean ShadowMountPlus upgrade steps preserving `/data/eggoftime/`.

### Fixed
* **Windows + WSL2 launcher (`build.cmd`):** Replaced fragile `wslpath` subshell quoting with native `WSLENV` `/p` path translation so double-clicking `build.cmd` auto-detects `CT.nds` reliably across paths with spaces.
* **Documentation encoding:** Repaired UTF-8 encoding in `README.md` (`John Törnblom`) and aligned build/install documentation across the repository and release notes.

### Verification
* **Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-v0.2.0.zip` (`98.3 MiB`)
* **SHA-256:** `bab38d2f3b7007b2cd17b6c3c757544a9735ab9f060bfae552f72c1593a15cf3`

---

## [v0.1.0] — 2026-12-24

### Added
* Initial PlayStation 5 static-recompilation port of *Egg of Time* (`PPSA99395`) targeting AMD Zen 2 (`-march=znver2`) via Mesa RADV Vulkan and patched SDL3.
* Single-screen SNES-style default layout (`EGG_SINGLE_SCREEN=ON`) with built-in DS Mobiclip anime cutscene playback.
* Strict read/write path separation: read-only ROM loading from `/app0/rom/CT.nds` and writable saves, quick states, auto-resume snapshots, settings, mods, and logs under `/data/eggoftime/`.
* Self-contained, clean-room Builder Kit (`build.sh` and `build.cmd`) with automated ROM SHA-1 verification (`YQUE`, `YQUP`, `YQUJ`) and zero copyrighted game assets or prebuilt `eboot.bin` binaries.

### Verification
* **Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-v0.1.0.zip` (`86.4 MiB`)
* **SHA-256:** `d1c589d8e8c49ca4395ff952979a4d8b041c6a697d7cf3ed4b056b533833393a`
