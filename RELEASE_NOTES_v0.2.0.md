# Egg of Time PS5 Port v0.2.0 (All-in-One Builder Kit)

- **Fix #1 (single-screen world map):** Fixes the blurry world map when switched to single-screen mode by baking the 4x `scale2x` runtime objects into `prebuilt/runtime/*.o` (no separate patch step).
- **Fix #2 (PS5 dashboard art):** Updates the game icon and background title screen (`3840x2160` BC7 `pic0.dds` and `pic1.dds` in `ps5/sce_sys/`) when the game is highlighted on the PS5 main menu.
- **Clean-room kit:** Zero ROMs, generated C files, or binaries inside `PS5_EggOfTime-BuilderKit-v0.2.0.zip`.

## Build & Install (Windows + WSL2)
1. Extract `PS5_EggOfTime-BuilderKit-v0.2.0.zip` (open the inner folder containing `build.cmd`).
2. Place your *Chrono Trigger* DS ROM in that folder named `CT.nds`.
3. Double-click `build.cmd` (do not drag-and-drop `CT.nds` onto it—it automatically detects `CT.nds` in the folder and runs the WSL2 build).
4. Wait for `Build complete!` (exit code `0`). The output bundle is created at `dist\PPSA99395`.
5. Upload `dist\PPSA99395` (`eboot.bin` and `sce_sys/`) via PS5Upload over LAN or Wi-Fi to `/data/homebrew/PPSA99395`. If you are updating an existing install, avoid overwriting `/data/eggoftime/`—that folder holds your ROM data, saves, and cached state, so replacing it wipes progress or forces re-extraction.
