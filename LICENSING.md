# Licensing & Legal Notice

**PS5_EggOfTime** is an unofficial fan port of `power-pudu/egg-of-time` to the PlayStation 5, offered free of charge for non-commercial homebrew use. It is **not** affiliated with or endorsed by Square Enix, Nintendo, Sony Interactive Entertainment, or the upstream *Egg of Time* maintainers.

## No Copyrighted Game Assets Distributed
*Chrono Trigger* and all of its original code, graphics, audio, and script are the property of Square Enix. Neither this repository nor any Builder Kit release includes any ROM, extracted assets, generated game C code (`gen/*.c`), or precompiled `eboot.bin`. Users must supply their own legally dumped *Chrono Trigger* DS ROM (`YQUE` USA, `YQUP` Europe, or `YQUJ` Japan) and run the Builder Kit locally to produce their own PS5 title folder.

## Component Licenses
The combined executable links components under compatible open-source licenses; accordingly, this port and its Builder Kit are distributed under **GPL-3.0-or-later** (`licenses/GPL-3.0.txt`):

- **PS5_EggOfTime** (PS5 build glue, patches, custom icon): GPL-3.0-or-later (`licenses/GPL-3.0.txt`)
- **Egg of Time** (recompiler, `config/`, runtime, `minicoro`, `stb_truetype`): MIT (`licenses/EggOfTime-LICENSE.md`)
- **PixelMplus10 & Fusion Pixel Font 10px** (bundled UI glyphs): M+ Free Font License & SIL OFL 1.1 (`licenses/fusion-pixel-font.txt`)
- **SDL3** (with PS5 drivers from `PS5_DevilutionX`): Zlib (`licenses/Zlib.txt`)
- **PS5_DevilutionX** (`ps5/` SDL3 drivers, platform scaffold, build helpers): MIT / Zlib / GPL-3.0 (`licenses/MIT.txt`, `licenses/GPL-3.0.txt`)
- **PS5_Mesa / RADV** (`libvulkan_radeon.ps5.a`): MIT (`licenses/MIT.txt`)
- **PS5_Vulkan & PS5_PayloadSDK** (`libc.prx`, CRT, linker recipe, `ps5-native-tool`, platform layer): GPL-3.0-or-later (`licenses/PS5_Vulkan-LICENSE.txt`)
- **ds-decomp (`dsd`)**: MIT / Apache-2.0
