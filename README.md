# Egg of Time — Unofficial PlayStation 5 Port (`PPSA99395`)

An unofficial native PlayStation 5 homebrew port of [power-pudu/egg-of-time](https://github.com/power-pudu/egg-of-time) (the C11/SDL3 static recompilation of *Chrono Trigger* for Nintendo DS), compiled for AMD Zen 2 on [mihawk-99/PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan) (Mesa/RADV) and [griches/PS5_DevilutionX](https://github.com/griches/PS5_DevilutionX)'s PS5 SDL3 platform layer.

**Current Release: `v0.5.4`** | [Releases & Builder Kits](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases) | [Light Map Guide](docs/LIGHTS.md) | [Master Architecture Reference](docs/MASTER_REFERENCE.md) | [Changelog](CHANGELOG.md)

- **Visuals & Lighting:** 6-pass RADV **HD-2D Lite** post-processor (selective RGBA16F Dual Kawase bloom, BG surface relief, tilt-shift, era color grading), a **1,246-tag full-game HD-2D light map** across all 136 named areas with live-reload **Light tools**, reactive battle and boss lighting, and rippling lava, water and gates, **xBRZ 4×** real-time upscaling, and a **128 MiB Clock-LRU 4K `hd_pack.bin` NVMe streamer** (Dual-Index Live-Palette + Dual-Layer HD Alpha-Blending) with curated 4K PS5 defaults and an **OLED** color profile.
- **Media, Trophies & Builds:** **FFmpeg 8.1.4** for 4K/1080p MP4 cutscenes, Steam HD assets, and custom audio mods; **32 built-in offline PS5 trophies** (including the exclusive **Master of Time** Platinum) with chimes; and **zero-install portable Windows & Linux Builder Kits** that compile your own `CT.nds` locally in ~2 minutes.

> **Legal Notice:** No ROMs, copyrighted game assets, extracted game data, generated game C code, or prebuilt `eboot.bin` binaries are included in this repository or its releases. You must supply your own legally dumped *Chrono Trigger* DS ROM (`YQUE` USA, `YQUP` Europe, or `YQUJ` Japan) to build your own PS5 package locally.
>
> This is an **unofficial fan port**, not affiliated with or endorsed by Square Enix, Nintendo, Sony Interactive Entertainment, or `power-pudu`. *Chrono Trigger* is a trademark of Square Enix; *PlayStation*, *PS5*, and *DualSense* are trademarks of Sony Interactive Entertainment Inc. Please do not report PS5 port issues to the upstream *Egg of Time* repository.

---

## Screenshots

<table>
  <tr>
    <td width="50%"><img src="docs/screenshots/1a.webp" alt="Screenshot 1a" /></td>
    <td width="50%"><img src="docs/screenshots/1b.webp" alt="Screenshot 1b" /></td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/screenshots/2a.webp" alt="Screenshot 2a" /></td>
    <td width="50%"><img src="docs/screenshots/2b.webp" alt="Screenshot 2b" /></td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/screenshots/3a.webp" alt="Screenshot 3a" /></td>
    <td width="50%"><img src="docs/screenshots/3b.webp" alt="Screenshot 3b" /></td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/screenshots/4a.webp" alt="Screenshot 4a" /></td>
    <td width="50%"><img src="docs/screenshots/4b.webp" alt="Screenshot 4b" /></td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/screenshots/5a.webp" alt="Screenshot 5a" /></td>
    <td width="50%"><img src="docs/screenshots/5b.webp" alt="Screenshot 5b" /></td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/screenshots/6a.webp" alt="Screenshot 6a" /></td>
    <td width="50%"><img src="docs/screenshots/6b.webp" alt="Screenshot 6b" /></td>
  </tr>
</table>

---

## Features & Status (`v0.5.4`)

- **Native PS5 execution:** Compiled for AMD Zen 2 (`-march=znver2`) using Mesa RADV Vulkan and patched SDL3.
- **Built-in offline trophy system (32 trophies + Platinum):** Fully offline, zero-account trophy tracking built directly into **System Settings → Achievements**:
  - **32 total trophies:** Tracks all **10 story milestones**, **8 side quests**, and **13 endings**, plus the PS5 port's exclusive 32nd Platinum trophy (**Master of Time**, unlocked automatically once all 31 base trophies are earned).
  - **Bronze / Silver / Gold / Platinum tiers & badges:** Extracts all 31 original art badges directly from your `CT.nds` ROM alongside a custom procedural Platinum trophy emblem, styled with tier-colored list stripes and sliding top-right PS5-navy unlock banners.
  - **Synthesized trophy unlock chimes:** Mixes a two-note bell chime (Bronze/Silver/Gold) and a 5-note ascending shimmer arpeggio (Platinum) directly into the PS5 audio stream, honoring your Master volume and mute settings.
  - **Console-native UI & offline persistence:** Displays live `X / 32` progress on the System Settings row, strips unused RetroAchievements login/keyboard fields on PS5, supports one-click **Reset all trophies** confirmation, and saves unlocks atomically to `/data/eggoftime/local_achievements.ini` (retroactively syncing progress when loading existing saves).
- **Curated 4K PS5 defaults, `Auto` filter coupling & tuned `OLED` color profile:** Fresh installs (and existing `eggoftime.ini` files via one-time `cfgver = 2` migration) lock in **11× internal resolution**, **77% zoom out**, **16:9 aspect**, **Smaller** zoomed-out text, **60 fps**, and **Graphics filter: `Auto`** (automatically selects crisp **`Sharp`** scaling with zero double-filtering whenever `hd_pack.bin` is active, and falls back to multi-threaded Zen 2 **xBRZ 4x** when no HD pack is installed). Adds a dedicated **`OLED`** color profile under **System Settings → Color** (true `0` black, lifted shadow toe to prevent dark-room crush, calibrated highlight roll-off) and hides desktop/mobile-only toggles on PS5.
- **Layer-aware HD-2D Lite lighting (`v0.5.2`):** 6-pass RADV Vulkan post-processor (`ps5_hd2d.c`, precompiled Vulkan 1.0 SPIR-V with zero `glslc` Builder Kit dependency) recorded directly inside SDL3's active Vulkan command buffer with zero stalls (`SDL_PS5_VulkanBeginCustomPass` / `EndCustomPass`). Uses a per-pixel DS hardware layer mask for selective RGBA16F Dual Kawase emissive bloom on alpha-blended lights, Time Gates, 3D/brighten magic effects, and pure-white sunlit windows while keeping party characters, NPCs, HUD, dialogue boxes, minimap, System Settings, and trophy popups unbloomed and crisp; pairs with World BG-only procedural Sobel micro-normal relief, gentle field/overworld tilt-shift (auto-disabled in battles, warps, menus, and FMVs), and ROM-driven *Chrono Trigger* era split-tone color grading (including End of Time and Spekkio's room). Configurable live under **System Settings → Picture → HD-2D Lighting** (`Off` / `Subtle` [default] / `Rich` / `Custom` with individual Bloom, BG surface relief, Tilt-shift depth, and Era color grade controls).
- **Full-game HD-2D light map (`v0.5.3`, extended in `v0.5.4`):** Torches, lamps, windows, lasers, and lava light the floor, walls, and characters around them with halos and sun rays in both xBRZ 4x and 4K HD packs. The shipped `lights.txt` holds `1,246` tags (`1,009` tiles, `69` kinds) across all `136` named areas; nothing is guessed from brightness, and black voids stay black. Adjust or add lights live with the in-game **Light tools** and your own `/data/eggoftime/mods/lights/lights.txt`, or tag rooms with the offline HTML tagger. See [docs/LIGHTS.md](docs/LIGHTS.md) and [docs/MASTER_REFERENCE.md](docs/MASTER_REFERENCE.md).
- **HD-2D effects pass (`v0.5.4`):**
  - **World effects:** save points, time gates, teleporters, Telepods, the Black Omen's beam pads and electric arcs give light.
  - **Reactive light:** spells, battle effects and bosses light the floor, walls and fighters around them in their own colours.
  - **Ripples and shimmer:** lava and water sway, gates tremble, and the air above lava shimmers. Characters, text boxes, shores and black stay still.
  - **Independent flames:** every flame, lamp and orb flickers in its own time. Windows, sun rays and Leene Square's night bulbs have less haze and more contrast.
  - **Verified on a PS5** in `Subtle` and `Rich`, with `xBRZ 4x` and with an EggHD Studio `hd_pack.bin`. Measured rooms hold 59.8 to 60.2 fps, with about 5 ms or more of each 16.7 ms frame to spare.
- **4K Binary HD Pack Streamer, Dual-Index Live-Palette & Dual-Layer HD Alpha-Blending (`hd_pack.bin`):** Supports full-game 4× AI-upscaled texture packs (`138,000+` tiles) streamed off PS5 NVMe through a lock-free, thread-safe **128 MiB Clock-LRU cache** (`< 10 ms` boot, ~140 MiB total RAM, safely inside PS5's 1 GiB limit). **Dual-Index Live-Palette (`indexed = 2`)** texels blend two live DS palette entries per pixel in 17 steps, while **Dual-Layer HD Alpha-Blending** composites both translucent overlays (2300 AD dome fog, Death Peak snow, End of Time pillars, water ripples) and the room/sprites underneath at full 4× HD per texel. Automatically seals 100% opaque native DS tiles (`GfxHdTile.opaque`) against AI-upscaled corner-texel pinholes over lower layers (such as black room borders over portal backgrounds), and pairs with native TrueType UI/dialogue fonts (`mods/graphics/fonts/`).
- **High-resolution cutscenes & custom audio (`EGG_MEDIA=ON`):** Powered by a minimal Zen 2 AVX2 static build of **FFmpeg 8.1.4** (6 decode threads):
  - **4K/1080p MP4 replacement cutscenes:** Drop H.264 or H.265 `.mp4` files (`op_ds.mp4`, `m1_ds.mp4`–`m7_ds.mp4`, `enosp1_ds.mp4`, `enosp2_ds.mp4`) into `/data/eggoftime/mods/cutscenes/`.
  - **Steam HD cutscenes, audio & extended rooms:** Drop your own Steam copy's `resources.bin` and `001.dat`–`008.dat` into `/data/eggoftime/steam/` — auto-detected on boot or scanned safely via **System Settings → Connect Steam version** (no desktop folder-picker crash).
  - **Custom music & sound mods:** Supports OGG Vorbis, Opus, FLAC, MP3, WAV, M4A/AAC, HCA, and MSU-1 `.pcm` replacements in `/data/eggoftime/mods/music/` and `/data/eggoftime/mods/sounds/`.
  - **Built-in DS cutscenes:** Original Nintendo DS Mobiclip anime cutscenes continue to play out of the box when no replacement is present.
- **4K PS5 dashboard artwork:** Custom logo-free `512×512` home-screen icon (`icon0.png`) and `3840×2160` BC7 background art (`pic0.dds` / `pic1.dds`).
- **Built-in PS5 diagnostics:** Automatic signal and `rt_fatal()` handler writes `/data/eggoftime/crash.log` (signal or fatal error, faulting address, PIE-relative `rip` offset, frame-pointer backtrace, and a 48-line log ring buffer with `klog` fallback) alongside flushed setting-change traces in `/data/eggoftime/eggoftime.log`. Since `v0.5.4` that log also shows what the light map loaded (`lights:`) and, every 10 seconds, frame rate, late frames and the time of each step (`perf:`; `EGG_PERF_LOG=<seconds>` in `/data/eggoftime/env.txt` changes the interval, `0` turns it off).
- **Clean read/write storage separation:** The ROM loads read-only from `/app0/rom/CT.nds`, while saves (`.sav`), quick states (`.state`), auto-resume snapshots (`.resume`), offline trophies (`local_achievements.ini`), settings (`eggoftime.ini`, `controls.ini`), mods (`mods/`), optional Steam files (`steam/`), and logs (`eggoftime.log`, `crash.log`) live in `/data/eggoftime/` so they survive title updates and work on read-only `/app0/` mounts.
- **Hardware tested:** Launch Disc Edition PS5 (FW 13.42) running Y2JB, `kstuff-lite`, `elfldr`, ShadowMountPlus, and PS5Upload.
- **Not enabled in `v0.5.4`:** Online RetroAchievements (`EGG_RETROACHIEVEMENTS=OFF`) — replaced natively on PS5 by the built-in offline trophy system.

---

## Quick Build Using the Builder Kit (Recommended — ~2 Minutes)

The clean-room **Builder Kits** on the [Releases page](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases) bundle only open-source, non-copyrighted components (prebuilt runtime objects, `libxbrz.a`, static FFmpeg 8.1.4 libs, patched SDL3, Mesa RADV static driver, `dsd`, and PS5 linker/signing tools) so you only recompile and link your own verified *Chrono Trigger* DS ROM (`CT.nds` — USA `YQUE`, Europe `YQUP`, or Japan `YQUJ`) locally.

### Option A: Windows 10/11 (64-bit x64 — Zero Installs Required, Recommended)

No WSL2, Ubuntu, Python, Clang, Visual C++ Redistributable, or Administrator privileges required — everything is bundled and runs natively on Windows (including inside folder paths containing spaces).

1. Download and extract **`PS5_EggOfTime-BuilderKit-Windows-v0.5.4.zip`** from [Releases](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases).
2. Rename your verified *Chrono Trigger* DS ROM to **`CT.nds`** and place it inside the extracted folder beside `build.cmd`.
3. Double-click **`build.cmd`** and wait ~2 minutes for **`SUCCESS!`**.
4. Your ready-to-install PS5 title folder (~211 MiB) is created at `dist\PPSA99395\`.

### Option B: Linux / WSL2 (64-bit x86-64)

1. Install the minimal host build tools once:

   ~~~bash
   sudo apt update && sudo apt install -y clang lld llvm python3 unzip
   ~~~

2. Download and extract **`PS5_EggOfTime-BuilderKit-Linux-v0.5.4.zip`** from [Releases](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases) and run:

   ~~~bash
   cd PS5_EggOfTime-BuilderKit-Linux-v0.5.4
   bash build.sh /path/to/CT.nds
   ~~~

   *(Note: If you prefer launching the Linux kit's `build.cmd` from Windows via WSL2, make sure Ubuntu is your default WSL distro with `wsl --set-default Ubuntu`.)*

3. Wait ~2 minutes for **`SUCCESS!`** Your ready-to-install PS5 title folder (~211 MiB) is created at `dist/PPSA99395/`.

---

## Installing on Your PS5

1. Enable your PS5 jailbreak stack (`kstuff` / `kstuff-lite`, `elfldr`, and ShadowMountPlus).
2. Using **PS5Upload File Explorer** (LAN or Wi-Fi) or FTP, upload **only** the unpacked `dist/PPSA99395/` folder (containing `eboot.bin`, `lights.txt`, `rom/CT.nds`, `sce_module/libc.prx`, `sce_sys/`, `mods/`, and `licenses/` — **not** the outer Builder Kit workspace folder) to:

   ~~~text
   /data/homebrew/PPSA99395/
   ~~~

   > **Note:** Do **not** use *Stream & Install* — upload the unpacked `PPSA99395` directory itself.

3. Open **ShadowMountPlus** to detect and mount `PPSA99395`, then launch **Egg of Time** from the PS5 home screen.
4. *(First-launch tip)* If the screen stays black on the very first launch while RADV builds initial shaders, close the app and launch it once or twice more.
5. *(Saves or resume prompt missing after a reboot?)* Make sure **ShadowMountPlus** is actively running with `[FAKELIB]` enabled so `/data` is mounted inside `PPSA99395`'s sandbox. Launching without `/data` mounted temporarily hides `/data/eggoftime/` (your saves are not deleted — reboot, re-run ShadowMountPlus, and relaunch).

### Updating from an Earlier Version (Preserves Saves & Trophies)

ShadowMountPlus holds an active mount lock on `/data/homebrew/PPSA99395/` while a title is installed. To upgrade cleanly without losing progress:

1. Close **Egg of Time** completely on your PS5.
2. Open **ShadowMountPlus** (on-console or at `http://<PS5-IP>:10101`), go to **Library → `PPSA99395`**, run **Uninstall** (clears cached home-screen artwork), and then run **Delete source** to remove the old `/data/homebrew/PPSA99395/` folder.
3. Upload the newly built `dist/PPSA99395/` folder to `/data/homebrew/PPSA99395/` via PS5Upload or FTP, then remount with ShadowMountPlus.
4. **Do not delete or overwrite `/data/eggoftime/`** — that directory stores all of your saves, quick states, auto-resume snapshots, offline trophies (`local_achievements.ini`), settings, mods, and optional Steam files.
5. *(Upgrading from `v0.5.0` or earlier)* On first launch, `v0.5.1+` migrates existing `eggoftime.ini` files once (`cfgver = 2`) to the curated 4K PS5 defaults (`11x`, `77%` zoom out, `16:9`, `Smaller` text, `60 fps`, `Auto` filter); any changes you make afterward are preserved normally.

### PS5 File Locations

- **Title & ROM (read-only):** `/data/homebrew/PPSA99395/` (mounted as `/app0/`)
- **Saves, States, Trophies, Settings, Mods & Logs (writable):** `/data/eggoftime/` (`saves/CT.sav`, `saves/CT.state`, `saves/CT.resume`, `local_achievements.ini`, `eggoftime.ini`, `controls.ini`, `eggoftime.log`, `crash.log`, `mods/`)
- **Optional Steam HD Assets (writable):** `/data/eggoftime/steam/` (`resources.bin` + `001.dat`–`008.dat`)
- **Optional 4K HD Pack & Custom Fonts (writable):** `/data/eggoftime/mods/graphics/hd_pack.bin` and `/data/eggoftime/mods/graphics/fonts/msg/{big,small}/` (user-supplied `.ttf` + `font.ini`)
- **HD-2D Light Map (shipped & live override):** `/data/homebrew/PPSA99395/lights.txt` (shipped beside `eboot.bin`) and optional live-reload override at `/data/eggoftime/mods/lights/lights.txt` (reloads in ~2 s with **Light tools** enabled)

---

### Optional 4K HD Texture Packs & Custom Fonts (`v0.5.0+`)

No copyrighted ROM assets, upscaled packs, or commercial fonts are bundled in this repository. To build and stream your own full-game 4× HD pack without exhausting PS5 RAM:

1. **Pack your upscaled `sheets/`, `frames/`, and `screens/` PNG tree** into a 4 KiB-aligned `hd_pack.bin`:
   ```bash
   python3 ps5/tools/pack_hd.py --rom /path/to/CT.nds --src /path/to/graphics --out hd_pack_v1.bin
   ```
2. **Convert to Dual-Index Live-Palette (`v2`, recommended)** so shared tilesets, BG3 overlays, fades, and animated tiles retain 100% live DS palettes:
   ```bash
   cc -O3 -pthread ps5/tools/convert_hd_livepal.c -o convert_hd_livepal
   ./convert_hd_livepal hd_pack_v1.bin hd_pack.bin
   python3 ps5/tools/pack_hd.py --stamp-sha256 hd_pack.bin
   ```
3. **Install on PS5:** Copy `hd_pack.bin` to `/data/eggoftime/mods/graphics/hd_pack.bin`, ensure **System Settings → Mods** is enabled, and leave **Graphics filter** on **`Auto`** (the `v0.5.1` default, which automatically runs crisp **`Sharp`** 4K scaling without double-filtering over 4× HD art and falls back to **`xBRZ 4x`** if `hd_pack.bin` is removed).
4. **(Optional) Crisp 4K TrueType text:** Drop a single bold `.ttf` (such as Arial Bold or another bold sans-serif you own) plus a `font.ini` (`size = 9.5` in `msg/big/font.ini`, `size = 7.5` in `msg/small/font.ini`) into `/data/eggoftime/mods/graphics/fonts/msg/big/` and `/data/eggoftime/mods/graphics/fonts/msg/small/`, keeping only one `.ttf` per folder and leaving System Settings font size on default.

---

## Building Everything From Source

If you prefer to compile the full PS5 toolchain, RADV driver, SDL3, FFmpeg 8.1.4, xBRZ 1.9, and runtime from scratch instead of using the Builder Kit:

1. Install host tools including `nasm` (for FFmpeg x86-64 AVX2 assembly): `sudo apt install -y clang lld llvm python3 ninja-build cmake nasm`.
2. Build [mihawk-99/PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan) (`bash tools/setup-native-dependencies.sh`, `make libc`, `bash tools/build-radv.sh release`), and copy `build/runtime-shim/ps5-native-tool` to `build/host/ps5-native-tool`.
3. Clone [power-pudu/egg-of-time](https://github.com/power-pudu/egg-of-time) beside this repository, place your verified `CT.nds` at `egg-of-time/rom/CT.nds`, run `dsd rom extract --rom rom/CT.nds --output-path extract`, and apply `ps5/patches/egg-of-time.patch`.
4. Run `bash ps5/tools/build.sh` inside `PS5_EggOfTime` (automatically builds SDL3, FFmpeg 8.1.4, and xBRZ 1.9, and stages `ps5/lights.txt` beside `eboot.bin`), then copy `CT.nds` into `dist/PPSA99395/rom/CT.nds`. If you modify GLSL shaders under `ps5/shaders/`, recompile the SPIR-V header first with `bash ps5/tools/build-shaders.sh` (requires `glslc`, `spirv-opt`, and `spirv-val`).

---

## Release History

See [CHANGELOG.md](CHANGELOG.md) and the [Releases page](https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases) for full details and SHA-256 checksums.

- **`v0.5.4`** — Added the **HD-2D effects pass**: light from save points, time gates, teleporters and electric arcs, reactive light from spells, battle effects and bosses, ripples and shimmer on lava, water and gates, and flames that each flicker in their own time (`1,246` tags, `1,009` tiles, `69` kinds); toned down windows and sun rays; kept the 2300 AD fog inside its room at 60 fps and torches lit below text boxes when zoomed out; added `lights:` and `perf:` lines to `eggoftime.log`; and removed the build PC's paths from both Builder Kits. Verified on a PS5 with `xBRZ 4x` and with an HD pack.
- **`v0.5.3`** — Added the **full-game HD-2D light map**: `1,011` hand-placed tags across every named area make torches, lamps, windows, lasers and lava light the floor, walls and characters around them, with halos, sun rays and guards that keep black voids black; added in-game **Light tools** (`Show lights` / `Capture rooms`) with live reload of your own `lights.txt`, an offline tagging page, and a full guide in [docs/LIGHTS.md](docs/LIGHTS.md).
- **`v0.5.2`** — Added **Layer-Aware HD-2D Lite Lighting** (6-pass RADV Vulkan RGBA16F Dual Kawase bloom, World BG-only Sobel micro-normal relief, field/overworld tilt-shift, and Overlay 12 *Chrono Trigger* era split-tone grading including End of Time and Spekkio's room) recorded directly inside SDL3's active Vulkan command buffer with zero stalls; added `Off` / `Subtle` / `Rich` / `Custom` controls under **System Settings → Picture**; kept party/NPC sprites, UI, dialogue, minimap, and trophy popups unbloomed and crisp; and added automatic opaque-tile pinhole sealing (`GfxHdTile.opaque`) so black room borders never leak lower-layer pixels through upscaled HD tile seams.
- **`v0.5.1`** — Added **Dual-Layer HD Alpha-Blending** (`runtime/video.h`, `runtime/video.c`, `runtime/display.c`) so 2300 AD dome fog, Death Peak snow, End of Time pillars, and water overlays composite at full 4× HD over HD rooms; locked curated 4K PS5 defaults (`11x`, `77%` zoom out, `16:9`, `Smaller` text, `60 fps`, `Auto` filter coupling) with one-time `cfgver = 2` migration; added a tuned **`OLED`** color profile; hid desktop/mobile-only toggles on PS5; added `EGG_LOG_MISSES=1` VRAM tile-miss logging (`runtime/gfx_mod.c`); and fixed `pack_hd.py` packing precedence (`sheets/` → `screens/` → `frames/`) with safe unpaletted fallback.
- **`v0.5.0`** — Added binary `hd_pack.bin` streaming via a lock-free, thread-safe **128 MiB Clock-LRU cache** (`runtime/gfx_mod.c`, `< 5 ms` boot under PS5's 1 GiB RAM cap), **Dual-Index Live-Palette (`indexed = 2`)** 17-step live DS palette blending in `runtime/display.c` for seamless shared tilesets, BG3 layers, fades, and animated tiles, plus clean-room host packing/conversion tools (`ps5/tools/pack_hd.py`, `ps5/tools/convert_hd_livepal.c`) and refreshed Linux & Windows Builder Kits.
- **`v0.4.4`** — Fixed a cross-thread `SIGSEGV` crash in **System Settings → Controls** when rendering PlayStation face-button icons alongside background screen prompts (`ui_button_token()` no longer returns a shared static struct), added defensive icon-family and symbol bounds guards, and updated README screenshots and `CT.nds` instructions.
- **`v0.4.3`** — Added a **100% native, zero-install Portable Windows Builder Kit** (`PS5_EggOfTime-BuilderKit-Windows-v0.4.3.zip`) bundling portable `dsd.exe`, Python 3.13.13, Clang/LLD 18.1.8, and static `ps5-native-tool.exe` — Windows 10/11 users no longer need WSL2, Ubuntu, or any installed dependencies (plus clearly named Linux/WSL2 Builder Kit).
- **`v0.4.2`** — Fixed Builder Kit builds in paths containing spaces (`xargs -0` and staged `prospero-lld` quoting), added `LLVM_BINDIR` preflight validation for matching `ld.lld`/`llvm-nm`, redirected `ps5dl_tmpfile()` to writable `/data/eggoftime/`, removed unused template scripts, and cleaned up README formatting.
- **`v0.4.1`** — Fixed false trophy unlocks during Time Gate warps and cutscenes, hooked `rt_fatal()` into `/data/eggoftime/crash.log` with a 48-line log ring buffer and `klog` fallback, hardened offline trophy saves, and documented ShadowMountPlus `/data` sandbox mounting.
- **`v0.4.0`** — Built-in offline PS5 trophy system (32 trophies including exclusive **Master of Time** Platinum, Bronze/Silver/Gold/Platinum tiers & colored banners, ROM-extracted badges, synthesized unlock chimes, clean console Achievements menu) plus automatic `/data/eggoftime/crash.log` & setting-change diagnostics.
- **`v0.3.0`** — Multi-threaded Zen 2 **xBRZ 4×** real-time pixel-art upscaling, **FFmpeg 8.1.4** (`EGG_MEDIA=ON`) for 4K/1080p MP4 cutscenes and custom music/SFX mods, and crash-free PS5 **Connect Steam version** (`/data/eggoftime/steam/`).
- **`v0.2.0`** — 4× Scale2x single-screen world map upscaling, 4K BC7 PS5 dashboard art (`pic0.dds` / `pic1.dds`) + updated `512×512` `icon0.png`, and hardened `WSLENV` Windows `build.cmd` launcher.
- **`v0.1.0`** — Initial PlayStation 5 port (`PPSA99395`), `/app0/` vs. `/data/eggoftime/` storage separation, and clean-room Builder Kit.

---

## Credits & Acknowledgements

### Core Port, Recompiler, Media & Toolchain

- **[power-pudu/egg-of-time](https://github.com/power-pudu/egg-of-time)** — *Egg of Time* static recompiler, Nintendo DS runtime, offline achievement checks, and bundled third-party runtime components (`minicoro`, `stb_truetype`, `PixelMplus10` by M+ FONTS PROJECT, and `Fusion Pixel Font 10px` by TakWolf) (MIT / SIL OFL 1.1)
- **[xBRZ 1.9 by Zenju](https://sourceforge.net/projects/xbrz/)** — High-quality real-time pixel-art upscaling filter (`xBRZ 4x`) (GPL-3.0)
- **[FFmpeg 8.1.4](https://ffmpeg.org/)** — Audio/video demuxing, decoding, and resampling (`libavformat`, `libavcodec`, `libavutil`, `libswscale`, `libswresample`) for HD cutscenes and audio mods (LGPL-2.1-or-later)
- **[AetiasHax/ds-decomp](https://github.com/AetiasHax/ds-decomp)** — `dsd` Nintendo DS ROM extraction and decompilation toolkit
- **[mihawk-99/PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan)** — Native PlayStation 5 Vulkan driver stack, `PS5_Mesa` (RADV), and `PS5_PayloadSDK` fork (GPL-3.0-or-later / MIT)
- **[Mesa 3D / RADV](https://gitlab.freedesktop.org/mesa/mesa)** — Open-source Vulkan driver for AMD Radeon GPUs (MIT)
- **[griches/PS5_DevilutionX](https://github.com/griches/PS5_DevilutionX)** — Gary Riches' PS5 SDL3 video/audio/pad drivers, runtime shims, and CMake/linker templates (MIT / zlib / GPL-3.0)
- **[libsdl-org/SDL](https://github.com/libsdl-org/SDL)** — Simple DirectMedia Layer 3 (zlib License)
- **[BlackBearReloaded](https://github.com/blackbearreloaded/ps5-native-app-boilerplate)** — `ps5-native-app-boilerplate`, clean-room `libc.prx` runtime shim, and ELF-to-FSELF tooling (GPL-3.0-or-later; referencing [SvenGDK/SharpProspero](https://github.com/SvenGDK/SharpProspero))
- **[John Törnblom (`ps5-payload-dev`)](https://github.com/ps5-payload-dev/sdk)** — `ps5-payload-dev/sdk` and `elfldr` (GPL-3.0-or-later)
- **[zlib](https://zlib.net/)** — Compression library used by host ELF/FSELF conversion tools (zlib License)
- **[LLVM / Clang / LLD 18.1.8](https://llvm.org/) via [mstorsjo/llvm-mingw](https://github.com/mstorsjo/llvm-mingw)** — Portable Windows cross-compiler and linker bundled in the Windows Builder Kit (Apache-2.0 with LLVM Exception / ISC / MinGW-w64 winpthreads)
- **[Python 3.13.13](https://www.python.org/)** — Official Windows embeddable runtime bundled in the Windows Builder Kit (PSF License 2.0)

### PS5 Homebrew Ecosystem (Tested Runtime & Deployment Stack)

- **[drakmor/ShadowMountPlus](https://github.com/drakmor/ShadowMountPlus)** — Automated background title mounter and library manager
- **[phantomptr/ps5upload](https://github.com/phantomptr/ps5upload)** — High-speed PS5 file transfer and console management tool
- **[Gezine/Y2JB](https://github.com/Gezine/Y2JB)** — PS5 YouTube userland entry point
- **[EchoStretch/kstuff-lite](https://github.com/EchoStretch/kstuff-lite)** & **sleirsgoevy** — PS5 kernel and FSELF patches

---

## License

This port and its build scripts are distributed under the **GNU General Public License v3.0 or later (`GPL-3.0-or-later`)**. See [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md) for component-by-component licensing and third-party notices.
