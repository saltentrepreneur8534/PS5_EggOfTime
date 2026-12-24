# Egg of Time - Unofficial PlayStation 5 Port (`PPSA99395`)

An unofficial PlayStation 5 homebrew port of [`power-pudu/egg-of-time`](https://github.com/power-pudu/egg-of-time) (the native C11/SDL3 static recompilation of *Chrono Trigger* for Nintendo DS), built with [`PS5_Vulkan`](https://github.com/mihawk-99/PS5_Vulkan) (Mesa/RADV) and [`PS5_DevilutionX`](https://github.com/griches/PS5_DevilutionX)'s PS5 SDL3 platform layer.

> **Legal Notice:** No ROMs, copyrighted game assets, generated game code, or prebuilt `eboot.bin` binaries are included in this repository or its releases. You must provide your own legally dumped *Chrono Trigger* DS ROM (`YQUE` USA, `YQUP` Europe, or `YQUJ` Japan) to build your own PS5 package locally.
>
> This is an **unofficial fan port**, not affiliated with Square Enix, Nintendo, Sony Interactive Entertainment, or `power-pudu`. Please do **not** report PS5 issues to the upstream *Egg of Time* repository.

---

## Features & Status (v0.1.0)
- Native PS5 execution via Mesa RADV Vulkan + patched SDL3 (`-march=znver2`).
- Single-screen SNES-style layout enabled by default (`EGG_SINGLE_SCREEN=ON`).
- Built-in DS Mobiclip anime cutscenes supported out of the box.
- Clean read/write separation: ROM loads read-only from `/app0/rom/CT.nds`; saves (`.sav`), quick states (`.state`), auto-resume (`.resume`), settings (`.ini`), mods, and logs are stored in `/data/eggoftime/` so they survive title updates and work on read-only `/app0/` mounts.
- Tested on base Disc Edition PS5 (FW 13.42, Y2JB, `kstuff-lite`, `elfldr`, `ShadowMountPlus`).
- **Not yet enabled in v0.1.0:** External FFmpeg media packs (`EGG_MEDIA`) and RetroAchievements (`EGG_RETROACHIEVEMENTS`).

---

## Quick Build Using the Builder Kit (Recommended - ~1-2 Minutes)

The **Builder Kit** on the [Releases page](https://github.com/SaltEntrepreneur8534/PS5_EggOfTime/releases) bundles the non-copyrighted prebuilt runtime, patched SDL3, Mesa RADV driver, and PS5 linker tools so you only recompile and link your own ROM locally.

### Prerequisites
- **Linux** or **Windows 10/11 with WSL2 (Ubuntu)**
- Install the minimal host tools inside Ubuntu/WSL2 once:

~~~bash
sudo apt update && sudo apt install -y clang lld llvm python3 unzip
~~~

- Your own verified *Chrono Trigger* DS dump (`CT.nds` - USA `YQUE`, Europe `YQUP`, or Japan `YQUJ`).

### Build Steps
1. Download and extract **`PS5_EggOfTime-BuilderKit-v0.1.0.zip`** from Releases.
2. **Windows (WSL2):** Place `CT.nds` inside the extracted folder and double-click **`build.cmd`** (or drag and drop `CT.nds` onto `build.cmd`).
   **Linux / Ubuntu terminal:**

~~~bash
cd PS5_EggOfTime-BuilderKit-v0.1.0
bash build.sh /path/to/CT.nds
~~~

3. When finished, your ready-to-install PS5 folder is at **`dist/PPSA99395/`**.

---

## Installing on Your PS5

1. Enable your jailbreak stack (`kstuff` / `kstuff-lite`, `elfldr`, and `ShadowMountPlus`).
2. Using **PS5Upload File Explorer** (or FTP), upload the entire **`PPSA99395`** folder to:

~~~text
/data/homebrew/PPSA99395/
~~~

   *(Do not use Stream & Install - upload the unpacked `PPSA99395` directory itself.)*
3. Let **ShadowMountPlus** mount `PPSA99395`, then launch **Egg of Time** from the PS5 home screen.
4. *(Tip)* On the very first launch, if the screen stays black while RADV builds initial shaders, close the app and launch it once more.

### PS5 File Locations
- **Title & ROM (read-only):** `/data/homebrew/PPSA99395/` (mounted as `/app0/`)
- **Saves, States & Settings (writable):** `/data/eggoftime/` (`saves/CT.sav`, `saves/CT.state`, `saves/CT.resume`, `eggoftime.ini`, `controls.ini`, `eggoftime.log`, `mods/`)

---

## Building Completely From Source (Advanced)

If you prefer not to use the prebuilt Builder Kit:
1. Build [`PS5_Vulkan`](https://github.com/mihawk-99/PS5_Vulkan) (`setup-native-dependencies.sh`, `make libc`, `tools/build-radv.sh release`, and copy `build/runtime-shim/ps5-native-tool` to `build/host/ps5-native-tool`).
2. Clone [`power-pudu/egg-of-time`](https://github.com/power-pudu/egg-of-time) beside this repository, place `CT.nds` in `egg-of-time/rom/CT.nds`, run `dsd rom extract --rom rom/CT.nds --output-path extract`, and apply `ps5/patches/egg-of-time.patch`.
3. Run `bash ps5/tools/build.sh` inside `PS5_EggOfTime`, then copy `CT.nds` into `dist/PPSA99395/rom/CT.nds`.

---

## Credits & Licenses
- **power-pudu** - *Egg of Time* static recompiler and runtime (MIT)
- **Mihawk-99** - `PS5_Vulkan`, `PS5_Mesa` (RADV), and `PS5_PayloadSDK` fork (GPL-3.0-or-later / MIT)
- **griches** - `PS5_DevilutionX` PS5 SDL3 drivers, shims, and build templates (MIT / Zlib / GPL-3.0)
- **BlackBearReloaded** & **John Törnblom** - `ps5-native-app-boilerplate` and `ps5-payload-dev/sdk`
- **drakmor** - `ShadowMountPlus`

Licensed under **GPL-3.0-or-later**. See `LICENSE` and `LICENSING.md` for full details.

## Releases & Fixes
- **v0.1.0**: Initial clean-room PS5 Builder Kit (`PPSA99395`).
- **v0.2.0**: All-in-one builder kit (`build.cmd` auto-detects `CT.nds` and outputs `dist\PPSA99395`), Fix #1 (single-screen world map clarity), and Fix #2 (4K BC7 `pic0.dds`/`pic1.dds` dashboard art).
# Egg of Time PS5 Port v0.2.0 (All-in-One Builder Kit)

- **Fix #1 (single-screen world map):** Fixes the blurry world map when switched to single-screen mode by baking the 4x `scale2x` runtime objects into the kit (no separate patch step).
- **Fix #2 (PS5 dashboard art):** Updates the game icon and background title screen (`3840x2160` BC7 `pic0.dds` and `pic1.dds` in `ps5/sce_sys/`) when the game is highlighted on the PS5 main menu.
- **Clean-room kit:** Zero ROMs, generated C files, or binaries inside `PS5_EggOfTime-BuilderKit-v0.2.0.zip`.

## Build & Install (Windows + WSL2)
1. Extract `PS5_EggOfTime-BuilderKit-v0.2.0.zip` (open the inner folder containing `build.cmd`).
2. Place your *Chrono Trigger* DS ROM in that folder named `CT.nds`.
3. Double-click `build.cmd` (do not drag-and-drop `CT.nds` onto it-it automatically detects `CT.nds` in the folder and runs the WSL2 build).
4. Wait for `Build complete!` (exit code `0`). The output bundle is created at `dist\PPSA99395`.
5. Upload `dist\PPSA99395` (`eboot.bin` and `sce_sys/`) via PS5Upload over LAN or Wi-Fi to `/data/homebrew/PPSA99395`. If you are updating an existing install, avoid overwriting `/data/eggoftime/`-that folder holds your ROM data, saves, and cached state, so replacing it wipes progress or forces re-extraction.
