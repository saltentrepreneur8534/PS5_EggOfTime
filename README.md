# Egg of Time — Unofficial PlayStation 5 Port (`PPSA99395`)

An unofficial PlayStation 5 homebrew port of [power-pudu/egg-of-time](https://github.com/power-pudu/egg-of-time) (the native C11/SDL3 static recompilation of *Chrono Trigger* for Nintendo DS), powered by [mihawk-99/PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan) (Mesa/RADV), [griches/PS5_DevilutionX](https://github.com/griches/PS5_DevilutionX)'s PS5 SDL3 platform layer, **xBRZ 1.9**, and **FFmpeg 8.1.4**.

> **Legal Notice:** No ROMs, copyrighted game assets, extracted game data, generated game C code, or prebuilt `eboot.bin` binaries are included in this repository or its releases. You must supply your own legally dumped *Chrono Trigger* DS ROM (`YQUE` USA, `YQUP` Europe, or `YQUJ` Japan) to build your own PS5 package locally.
>
> This is an **unofficial fan port**, not affiliated with or endorsed by Square Enix, Nintendo, Sony Interactive Entertainment, or `power-pudu`. *Chrono Trigger* is a trademark of Square Enix; *PlayStation*, *PS5*, and *DualSense* are trademarks of Sony Interactive Entertainment Inc. Please do not report PS5 port issues to the upstream *Egg of Time* repository.

---

## Features & Status (`v0.3.0`)

* **Native PS5 execution:** Compiled for AMD Zen 2 (`-march=znver2`) using Mesa RADV Vulkan and patched SDL3.
* **Built-in 4× xBRZ real-time upscaling (`xBRZ 4x`):** Multi-threaded Zen 2 **xBRZ 1.9** scaler with alpha-aware `ABGR8888` sprite/UI blending, enabled by default on fresh installs and selectable anytime under **System Settings → Graphics filter** (`Off (Pixel)`, `Sharp`, `Smooth` [4× Scale2x], `xBRZ 4x`, `LCD (DS)`). Also powers the crisp single-screen world map.
* **High-resolution cutscenes & custom audio (`EGG_MEDIA=ON`):** Powered by a minimal Zen 2 AVX2 static build of **FFmpeg 8.1.4** (6 decode threads):
  * **4K/1080p MP4 replacement cutscenes:** Drop H.264 or H.265 `.mp4` files (`op_ds.mp4`, `m1_ds.mp4`–`m7_ds.mp4`, `enosp1_ds.mp4`, `enosp2_ds.mp4`) into `/data/eggoftime/mods/cutscenes/`.
  * **Steam HD cutscenes, audio & extended rooms:** Drop your own Steam copy's `resources.bin` and `001.dat`–`008.dat` into `/data/eggoftime/steam/` — auto-detected on boot or scanned safely via **System Settings → Connect Steam version** (no desktop folder-picker crash).
  * **Custom music & sound mods:** Supports OGG Vorbis, Opus, FLAC, MP3, WAV, M4A/AAC, HCA, and MSU-1 `.pcm` replacements in `/data/eggoftime/mods/music/` and `/data/eggoftime/mods/sounds/`.
  * **Built-in DS cutscenes:** Original Nintendo DS Mobiclip anime cutscenes continue to play out of the box when no replacement is present.
* **4K PS5 dashboard artwork:** Custom logo-free `512×512` home-screen icon (`icon0.png`) and `3840×2160` BC7 background art (`pic0.dds` / `pic1.dds`).
* **Clean read/write storage separation:** The ROM loads read-only from `/app0/rom/CT.nds`, while saves (`.sav`), quick states (`.state`), auto-resume snapshots (`.resume`), settings (`eggoftime.ini`, `controls.ini`), mods (`mods/`), optional Steam files (`steam/`), and logs (`eggoftime.log`) live in `/data/eggoftime/` so they survive title updates and work on read-only `/app0/` mounts.
* **Hardware tested:** Launch Disc Edition PS5 (FW 13.42) running Y2JB, `kstuff-lite`, `elfldr`, ShadowMountPlus, and PS5Upload.
* **Not enabled in `v0.3.0`:** RetroAchievements (`EGG_RETROACHIEVEMENTS=OFF`).

---

## Quick Build Using the Builder Kit (Recommended — ~2 Minutes)

The all-in-one, clean-room **Builder Kit** on the [Releases page](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases) bundles only open-source, non-copyrighted components (prebuilt runtime objects, `libxbrz.a`, static FFmpeg 8.1.4 libs, patched SDL3, Mesa RADV static driver, `dsd`, and PS5 linker/signing tools) so you only recompile and link your own ROM locally — no separate patches required.

### Prerequisites

* Linux or Windows 10/11 with **WSL2 (Ubuntu)**
* Install the minimal host build tools inside Ubuntu/WSL2 once:

~~~bash
sudo apt update && sudo apt install -y clang lld llvm python3 unzip
~~~

* Your own verified *Chrono Trigger* DS ROM dump named `CT.nds` (USA `YQUE`, Europe `YQUP`, or Japan `YQUJ`).

### Build Steps

1. Download and extract `PS5_EggOfTime-BuilderKit-v0.3.0.zip` from [Releases](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases) and open the extracted folder containing `build.cmd` and `build.sh`.
2. Run the builder for your platform:
   * **Windows (WSL2):** Place `CT.nds` inside the extracted folder and double-click `build.cmd` (do not drag-and-drop `CT.nds` onto `build.cmd` — it automatically detects `CT.nds` in the folder and runs the WSL2 build).
   * **Linux / WSL2 Terminal:**

~~~bash
cd PS5_EggOfTime-BuilderKit-v0.3.0
bash build.sh /path/to/CT.nds
~~~

3. Wait for `Build complete!` (exit code `0`). Your ready-to-install PS5 title folder is generated at `dist/PPSA99395/`.

---

## Installing on Your PS5

1. Enable your PS5 jailbreak stack (`kstuff` / `kstuff-lite`, `elfldr`, and ShadowMountPlus).
2. Using **PS5Upload File Explorer** (LAN or Wi-Fi) or FTP, upload the entire unpacked `dist/PPSA99395/` folder (containing `eboot.bin`, `rom/CT.nds`, `sce_module/libc.prx`, `sce_sys/`, `mods/`, and `licenses/`) to:

~~~text
/data/homebrew/PPSA99395/
~~~

> **Note:** Do **not** use *Stream & Install* — upload the unpacked `PPSA99395` directory itself.

3. Open **ShadowMountPlus** to detect and mount `PPSA99395`, then launch **Egg of Time** from the PS5 home screen.
4. *(First-launch tip)* If the screen stays black on the very first launch while RADV builds initial shaders, close the app and launch it once or twice more.

### Updating from an Earlier Version (Preserves Saves)

ShadowMountPlus holds an active mount lock on `/data/homebrew/PPSA99395/` while a title is installed. To upgrade cleanly without losing progress:

1. Close **Egg of Time** completely on your PS5.
2. Open **ShadowMountPlus** (on-console or at `http://<PS5-IP>:10101`), go to **Library → `PPSA99395`**, run **Uninstall** (clears cached home-screen artwork), and then run **Delete source** to remove the old `/data/homebrew/PPSA99395/` folder.
3. Upload the newly built `dist/PPSA99395/` folder to `/data/homebrew/PPSA99395/` via PS5Upload or FTP, then remount with ShadowMountPlus.
4. **Do not delete or overwrite `/data/eggoftime/`** — that directory stores all of your saves, quick states, auto-resume snapshots, settings, mods, and optional Steam files.
5. *(Upgrading from `v0.1.0`/`v0.2.0`)* Existing `eggoftime.ini` files preserve your previous filter choice — open **System Settings → Graphics filter** and select **`xBRZ 4x`** to enable the new upscaler.

### PS5 File Locations

* **Title & ROM (read-only):** `/data/homebrew/PPSA99395/` (mounted as `/app0/`)
* **Saves, States, Settings & Mods (writable):** `/data/eggoftime/` (`saves/CT.sav`, `saves/CT.state`, `saves/CT.resume`, `eggoftime.ini`, `controls.ini`, `eggoftime.log`, `mods/`)
* **Optional Steam HD Assets (writable):** `/data/eggoftime/steam/` (`resources.bin` + `001.dat`–`008.dat`)

---

## Building Everything From Source

If you prefer to compile the full PS5 toolchain, RADV driver, SDL3, FFmpeg 8.1.4, xBRZ 1.9, and runtime from scratch instead of using the Builder Kit:

1. Install host tools including `nasm` (for FFmpeg x86-64 AVX2 assembly): `sudo apt install -y clang lld llvm python3 ninja-build cmake nasm`.
2. Build [mihawk-99/PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan) (`bash tools/setup-native-dependencies.sh`, `make libc`, `bash tools/build-radv.sh release`), and copy `build/runtime-shim/ps5-native-tool` to `build/host/ps5-native-tool`.
3. Clone [power-pudu/egg-of-time](https://github.com/power-pudu/egg-of-time) beside this repository, place your verified `CT.nds` at `egg-of-time/rom/CT.nds`, run `dsd rom extract --rom rom/CT.nds --output-path extract`, and apply `ps5/patches/egg-of-time.patch`.
4. Run `bash ps5/tools/build.sh` inside `PS5_EggOfTime` (automatically builds SDL3, FFmpeg 8.1.4, and xBRZ 1.9), then copy `CT.nds` into `dist/PPSA99395/rom/CT.nds`.

---

## Release History

See [CHANGELOG.md](CHANGELOG.md) and the [Releases page](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases) for full details and SHA-256 checksums.

* **`v0.3.0`** — Multi-threaded Zen 2 **xBRZ 4×** real-time pixel-art upscaling, **FFmpeg 8.1.4** (`EGG_MEDIA=ON`) for 4K/1080p MP4 cutscenes and custom music/SFX mods, and crash-free PS5 **Connect Steam version** (`/data/eggoftime/steam/`).
* **`v0.2.0`** — 4× Scale2x single-screen world map upscaling, 4K BC7 PS5 dashboard art (`pic0.dds` / `pic1.dds`) + updated `512×512` `icon0.png`, and hardened `WSLENV` Windows `build.cmd` launcher.
* **`v0.1.0`** — Initial PlayStation 5 port (`PPSA99395`), `/app0/` vs. `/data/eggoftime/` storage separation, and clean-room Builder Kit.

---

## Credits & Acknowledgements

### Core Port, Recompiler, Media & Toolchain

* **[power-pudu/egg-of-time](https://github.com/power-pudu/egg-of-time)** — *Egg of Time* static recompiler, Nintendo DS runtime, and bundled third-party runtime components (`minicoro`, `stb_truetype`, `PixelMplus10` by M+ FONTS PROJECT, and `Fusion Pixel Font 10px` by TakWolf) (MIT / SIL OFL 1.1)
* **[xBRZ 1.9 by Zenju](https://sourceforge.net/projects/xbrz/)** — High-quality real-time pixel-art upscaling filter (`xBRZ 4x`) (GPL-3.0)
* **[FFmpeg 8.1.4](https://ffmpeg.org/)** — Audio/video demuxing, decoding, and resampling (`libavformat`, `libavcodec`, `libavutil`, `libswscale`, `libswresample`) for HD cutscenes and audio mods (LGPL-2.1-or-later)
* **[AetiasHax/ds-decomp](https://github.com/AetiasHax/ds-decomp)** — `dsd` Nintendo DS ROM extraction and decompilation toolkit
* **[mihawk-99/PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan)** — Native PlayStation 5 Vulkan driver stack, `PS5_Mesa` (RADV), and `PS5_PayloadSDK` fork (GPL-3.0-or-later / MIT)
* **[Mesa 3D / RADV](https://gitlab.freedesktop.org/mesa/mesa)** — Open-source Vulkan driver for AMD Radeon GPUs (MIT)
* **[griches/PS5_DevilutionX](https://github.com/griches/PS5_DevilutionX)** — Gary Riches' PS5 SDL3 video/audio/pad drivers, runtime shims, and CMake/linker templates (MIT / zlib / GPL-3.0)
* **[libsdl-org/SDL](https://github.com/libsdl-org/SDL)** — Simple DirectMedia Layer 3 (zlib License)
* **[BlackBearReloaded](https://github.com/blackbearreloaded/ps5-native-app-boilerplate)** — `ps5-native-app-boilerplate`, clean-room `libc.prx` runtime shim, and ELF-to-FSELF tooling (GPL-3.0-or-later; referencing [SvenGDK/SharpProspero](https://github.com/SvenGDK/SharpProspero))
* **[John Törnblom (`ps5-payload-dev`)](https://github.com/ps5-payload-dev/sdk)** — `ps5-payload-dev/sdk` and `elfldr` (GPL-3.0-or-later)
* **[zlib](https://zlib.net/)** — Compression library used by host ELF/FSELF conversion tools (zlib License)

### PS5 Homebrew Ecosystem (Tested Runtime & Deployment Stack)

* **[drakmor/ShadowMountPlus](https://github.com/drakmor/ShadowMountPlus)** — Automated background title mounter and library manager
* **[phantomptr/ps5upload](https://github.com/phantomptr/ps5upload)** — High-speed PS5 file transfer and console management tool
* **[Gezine/Y2JB](https://github.com/Gezine/Y2JB)** — PS5 YouTube userland entry point
* **[EchoStretch/kstuff-lite](https://github.com/EchoStretch/kstuff-lite)** & **sleirsgoevy** — PS5 kernel and FSELF patches

---

## License

This port and its build scripts are distributed under the **GNU General Public License v3.0 or later (`GPL-3.0-or-later`)**. See [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md) for component-by-component licensing and third-party notices.
