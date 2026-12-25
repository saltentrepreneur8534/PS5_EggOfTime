# Licensing & Third-Party Notices

**PS5_EggOfTime** (`PPSA99395`) is distributed as a whole under the **GNU General Public License v3.0 or later (`GPL-3.0-or-later`)** because it links against `GPL-3.0` PS5 toolchain, runtime, upscaler, and payload SDK components. Individual components retain their original upstream licenses as summarized below.

Full license texts are bundled in `licenses/` (and copied into every built `dist/PPSA99395/licenses/` package).

## Component License Summary

| Component | Upstream / Author | License | Bundled Text |
| :--- | :--- | :--- | :--- |
| **PS5_EggOfTime** (wrapper, patches, Builder Kit scripts) | `saltentrepreneur8534` | GPL-3.0-or-later | `LICENSE` / `licenses/GPL-3.0.txt` |
| **Egg of Time** (recompiler, DS runtime, `minicoro`, `stb_truetype`) | [power-pudu/egg-of-time](https://github.com/power-pudu/egg-of-time) | MIT (third-party headers MIT / Public Domain) | `licenses/EggOfTime-LICENSE.md` |
| **xBRZ 1.9** (`libxbrz.a` 4× pixel-art upscaler) | [Zenju](https://sourceforge.net/projects/xbrz/) | GPL-3.0 | `licenses/xBRZ-License.txt` |
| **FFmpeg 8.1.4** (`libavformat`, `libavcodec`, `libavutil`, `libswscale`, `libswresample`) | [FFmpeg Developers](https://ffmpeg.org/) | LGPL-2.1-or-later | `licenses/FFmpeg-LGPL-2.1.txt` |
| **PixelMplus10** (Japanese UI glyphs) | M+ FONTS PROJECT (Copyright 2002–2013) | Free Software / M+ Font License | `licenses/EggOfTime-LICENSE.md` |
| **Fusion Pixel Font 10px** (CJK UI glyphs) | TakWolf (with Ark Pixel Font, BoutiqueBitmap9x9, Galmuri) | SIL Open Font License 1.1 | `licenses/fusion-pixel-font.txt` |
| **dsd** (Nintendo DS ROM extractor) | [AetiasHax/ds-decomp](https://github.com/AetiasHax/ds-decomp) | MIT | `licenses/MIT.txt` |
| **PS5_Vulkan & PS5_PayloadSDK fork** | [mihawk-99/PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan) | GPL-3.0-or-later / MIT | `licenses/PS5_Vulkan-LICENSE.txt` |
| **Mesa 3D / RADV** (`libvulkan_radeon.ps5.a`) | [Mesa 3D](https://gitlab.freedesktop.org/mesa/mesa) & `PS5_Mesa` | MIT | `licenses/MIT.txt` |
| **PS5_DevilutionX PS5 Platform Layer** (`ps5/sdl/`, shims, CMake/linker templates) | [griches/PS5_DevilutionX](https://github.com/griches/PS5_DevilutionX) (Gary Riches) | MIT / zlib / GPL-3.0-or-later | `licenses/MIT.txt`, `licenses/Zlib.txt`, `licenses/GPL-3.0.txt` |
| **SDL3** (`libSDL3.a`) | [libsdl-org/SDL](https://github.com/libsdl-org/SDL) | zlib License | `licenses/Zlib.txt` |
| **ps5-native-app-boilerplate** (`libc.prx` clean-room shim & ELF/FSELF converter) | [BlackBearReloaded](https://github.com/blackbearreloaded/ps5-native-app-boilerplate) (referencing [SvenGDK/SharpProspero](https://github.com/SvenGDK/SharpProspero)) | GPL-3.0-or-later | `licenses/GPL-3.0.txt` |
| **ps5-payload-dev/sdk** | [John Törnblom](https://github.com/ps5-payload-dev/sdk) | GPL-3.0-or-later | `licenses/GPL-3.0.txt` |
| **zlib** (host ELF/FSELF compression) | [zlib](https://zlib.net/) | zlib License | `licenses/Zlib.txt` |
| **LLVM / Clang / LLD 18.1.8** (`clang-18.exe`, `ld.lld.exe`, `llvm-nm.exe`, `libc++.dll`, `libunwind.dll` via [mstorsjo/llvm-mingw](https://github.com/mstorsjo/llvm-mingw) — Windows Builder Kit host tool) | LLVM Project / Martin Storsjö | Apache-2.0 with LLVM Exception / ISC | `licenses/LLVM-Apache-2.0.txt` |
| **MinGW-w64 winpthreads** (`libwinpthread-1.dll` via `llvm-mingw` — Windows Builder Kit host tool) | [MinGW-w64](https://www.mingw-w64.org/) | MIT / BSD-3-Clause | `licenses/MinGW-w64-winpthreads.txt` |
| **Python 3.13.13 Embeddable** (`python.exe` & `vcruntime140.dll` — Windows Builder Kit host tool) | [Python Software Foundation](https://www.python.org/) | PSF License 2.0 | `licenses/Python-PSF-2.0.txt` |

## What Is Not Covered & Legal Boundaries

* **No Game Data:** *Chrono Trigger* (Nintendo DS), its ROMs, graphics, audio, scripts, extracted files (`extract/`), generated C code (`gen/*.c`), saves, and compiled `eboot.bin` binaries belong to their respective rights holders (Square Enix) and are **never** included in this repository or its Builder Kit releases.
* **No Proprietary Sony Files:** No Sony SDK files, proprietary runtime modules, encryption keys, or retail packages are included. `libc.prx` is a clean-room open-source compatibility shim.
* **Custom Presentation Art:** `ps5/sce_sys/icon0.png`, `pic0.dds`, and `pic1.dds` are original logo-free presentation assets created for this port.
* **Trademarks:** *Chrono Trigger* is a trademark of Square Enix. *Nintendo DS* is a trademark of Nintendo. *PlayStation*, *PS5*, and *DualSense* are trademarks of Sony Interactive Entertainment Inc. This project is an independent, non-commercial fan port and is not affiliated with or endorsed by Square Enix, Nintendo, Sony Interactive Entertainment, or `power-pudu`.
