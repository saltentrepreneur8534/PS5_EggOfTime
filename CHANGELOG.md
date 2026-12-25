# Changelog

All notable changes to **PS5_EggOfTime** (`PPSA99395`) are documented in this file.

## [v0.4.2] — 2026-12-25

### Fixed
- **Space-safe Builder Kit builds (`ps5/tools/package-builder-kit.sh`):** Switched `build.sh` C11 compilation to NUL-delimited `find -print0 | sort -z | xargs -0` and patched staged `prospero-lld` to quote `${PIE:+"$PIE"}` and `${LDSCRIPT:+"$LDSCRIPT"}`, preventing linker failures when extracted into Windows or Linux paths containing spaces.
- **Host toolchain preflight check (`ps5/tools/package-builder-kit.sh`):** Added `prospero-llvm-config --bindir` validation in `build.sh` to verify matching `ld.lld` and `llvm-nm` binaries exist before starting a build, and fixed trailing punctuation in `build.cmd`'s missing-ROM prompt.
- **Writable `tmpfile()` shim (`ps5/src/shims.c`):** Redirected `ps5dl_tmpfile()` from the nonexistent read-only `/app0/userdata/.tmp-%d` path to writable `/data/eggoftime/.tmp-%d`.

### Removed
- Removed unused `PS5_DevilutionX` template leftovers (`ps5/tools/setup-source.sh`, `ps5/tools/vm.sh`).

### Documentation
- Moved the 8 4K screenshots in `README.md` out of the Legal Notice blockquote into a dedicated **Screenshots** section and fixed list and code-fence indentation in the build and installation steps.

### Verification
- **Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-v0.4.2.zip` (`103.4 MiB` / `108431030` bytes)
- **Builder Kit SHA-256:** `a720a81a886627e94b7bc4ee503be77ddfe57e1bea95938227841853e510ae84`
- **Clean-Room Verification:** Isolated `/tmp` extraction + build verified (`eboot.bin` `68370666` bytes, SHA-256 `82c9c74ae4cc61de631d742a9dfaf612549bab9d68f2e130fca70fef67ef4d3f`); space-in-path build verified end-to-end; all 71 prebuilt `runtime/*.o` objects confirmed free of `gen/` dependencies via `ninja -t deps`; zero ROMs, generated C files, or binaries in repository or archive.
- **Hardware Verification:** Verified live trophy unlock, synthesized SPU unlock chime, trophy reset/re-sync, and 1 hour of crash-free gameplay on FW 13.42 PS5.

---

## [v0.4.1] — 2026-12-25

### Fixed
- **Time Gate warp & cutscene false-trophy unlocks (`runtime/local_achievements.c`):** Gated `la_frame()` behind `ss_play_started()`, `!ss_in_warp()`, and `!movie_running()` while clearing `held[]` counters during transitions, preventing transient warp/cutscene memory states (such as Lucca's Telepod → 600 AD transition) from prematurely unlocking trophies. Added unlock memory diagnostics (`bank`, `story`, `endings`) to `eggoftime.log`.
- **`rt_fatal()` crashlog capture & 48-line ring buffer (`ps5/src/crashlog.c`, `runtime/main.c`):** Added `ps5_crashlog_write_fatal()` so fatal runtime exits write `/data/eggoftime/crash.log` before `exit(1)` (locking `in_crash` against teardown overwrites), expanded `RING_SLOTS` from `8` to `48` so register and return-stack dumps are never truncated, and kept `log_output()` active (logging preserved `errno` to `klog`) even if `/data/eggoftime/eggoftime.log` cannot be opened.
- **Offline trophy save flushing (`runtime/local_achievements.c`):** Added explicit `fflush()` checking before `fclose()` and `SDL_RenamePath()` when writing `/data/eggoftime/local_achievements.ini`.

### Documentation
- **ShadowMountPlus `/data` sandbox troubleshooting (`README.md`):** Documented that ShadowMountPlus `[FAKELIB]` must be active to expose `/data/eggoftime/` inside `PPSA99395`'s sandbox so saves, resume snapshots, trophies, and logs persist across reboots.

### Verification
- **Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-v0.4.1.zip` (`103.4 MiB` / `108430910` bytes)
- **Builder Kit SHA-256:** `37cc8039adb9ab3f93f29f292e260847b6d8f7f2eec6761eb8ea21a909ca8af5`
- **Clean-Room Verification:** Isolated `/tmp` extraction + build verified (`eboot.bin` `68370666` bytes, SHA-256 `7435e3b69b1c862b5a6e119f9d40ff757a3f2ce2ba74e612b28c0707d729d39e`); all 71 prebuilt `runtime/*.o` objects confirmed free of `gen/` dependencies via `ninja -t deps`; zero ROMs, generated C files, or binaries in repository or archive.

---

## [v0.4.0] — 2026-12-24

### Added
- **Built-in offline PS5 trophy system (32 trophies + Platinum):** Activated and customized *Egg of Time*'s internal offline achievement tracker (`runtime/local_achievements.c`) natively for PlayStation 5 with zero account login or network sign-in required:
  - **32 trophies total:** 10 story milestones, 8 side quests, all 13 endings (synced from `ENDINGS_SEEN`), plus the PS5-exclusive 32nd Platinum trophy (**Master of Time** — automatically unlocks once all 31 base trophies are earned).
  - **Bronze / Silver / Gold / Platinum tiers:** Mapped achievement tiers (`5 / 10 / 25 / Platinum`) to **Bronze**, **Silver**, **Gold**, and **Platinum** labels with tier-colored stripes in the Achievements list (`runtime/touch_menu.c`) and matching accent bars on sliding top-right PS5-navy unlock banners (`runtime/display.c`).
  - **ROM-extracted & Platinum artwork:** Extracts all 31 square (`29×29`) gallery/ending art badges directly from the player's own `CT.nds` alongside a procedural Platinum trophy emblem for **Master of Time**.
  - **Synthesized trophy unlock chimes:** Added an atomic SPU mixer hook (`runtime/spu.c`, guarded against `SPU_CAPTURE`) that mixes a glassy two-note bell chime for Bronze/Silver/Gold and a 5-note ascending shimmer arpeggio for Platinum directly into the PS5 audio stream, honoring Master volume and mute settings.
  - **Console-native Achievements menu:** Stripped the 4 dead RetroAchievements login/text-input rows on PS5 (`runtime/system_menu.c`), added live `X / 32` progress on the System Settings row, landed the cursor safely on the first trophy below **Reset all trophies**, and added an offline RTC guard (`time(NULL) <= 0`) for `/data/eggoftime/local_achievements.ini`.
- **Built-in PS5 crash & setting diagnostics (`ps5/src/crashlog.c`):** Added an async-signal-safe `sigaction` handler (`SIGSEGV`, `SIGBUS`, `SIGILL`, `SIGFPE`, `SIGABRT`) that writes `/data/eggoftime/crash.log` with signal details, faulting address, PIE-relative `rip` offset, `rbp` backtrace, and the last 8 log lines, plus flushed `setting:` transition traces in `/data/eggoftime/eggoftime.log`.

### Verification
- **Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-v0.4.0.zip` (`103.4 MiB`)
- **Builder Kit SHA-256:** `1375fd3d3561fcbbcfee9640d5ace01147d627e7bff4e10956cad8bb4f322da7`
- **Clean-Room Verification:** Isolated `/tmp` extraction + build verified (`eboot.bin` `68368554` bytes, SHA-256 `3a14ec1249cfef2ac16fe6f32cc44be08a78efc3b95a1027415819cb6c5df295`); all 71 prebuilt `runtime/*.o` objects confirmed free of `gen/` dependencies; zero ROMs, generated C files, or binaries in repository or archive.

---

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
