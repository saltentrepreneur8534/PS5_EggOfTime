# Egg of Time PS5 Port v0.2.0 (All-in-One Builder Kit)

- **Fix #1 baked in:** 4x `scale2x` minimap runtime objects compiled into `prebuilt/runtime/*.o` (no separate patch step).
- **Fix #2 staged:** 3840x2160 BC7 `pic0.dds` and `pic1.dds` included in `ps5/sce_sys/`.
- **Clean-room kit:** Zero ROMs, generated C files, or binaries inside `PS5_EggOfTime-BuilderKit-v0.2.0.zip`.

## Build & Install (Windows + WSL2)
1. Extract `PS5_EggOfTime-BuilderKit-v0.2.0.zip` (use the inner folder containing `build.cmd`).
2. Place your *Chrono Trigger* DS ROM in that folder as `CT.nds` (or drag-and-drop onto `build.cmd`).
3. Run `build.cmd` (ensure the `wsl` invocation uses `wslpath` cleanly with no broken quotes).
4. Wait for `Build complete!` (exit code `0`). The output bundle is generated automatically at `dist\PPSA99395`.
5. Upload `dist\PPSA99395` (`eboot.bin` and `sce_sys/`) over LAN via PS5Upload to `/data/homebrew/PPSA99395` without overwriting `/data/eggoftime/`.
6. Refresh or re-mount `PPSA99395` in ShadowMountPlus so dashboard art reloads, then verify `SCENE_MAP_VIEW` in-game (close and reopen twice if a first-boot black screen occurs after shader prep).
