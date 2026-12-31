# PS5_EggOfTime (`PPSA99395`) — Complete Master Architecture, Build & Save-State Reference (`v0.1.0` → `v0.5.4`)

This document is the complete, self-contained technical record for **Egg of Time** (*Chrono Trigger* DS) ported natively to PlayStation 5 (`saltentrepreneur8534/PS5_EggOfTime`, Title ID `PPSA99395`) from initial toolchain bring-up on December 23, 2026 through **`v0.5.4` (`1ee93c8`)** on December 31, 2026. It consolidates every dependency, commit pin, architectural decision, source patch, Windows & Linux Builder Kit design, the `v0.5.0`/`v0.5.1` binary HD pack streamer, Dual-Index Live-Palette engine and Dual-Layer HD Alpha-Blending, curated 4K PS5 defaults (`cfgver = 2`) & `OLED` color profile, the `v0.5.2` HD-2D Lite post-processor, the `v0.5.3` full-game HD-2D light map, the `v0.5.4` effects pass, bold TrueType font tuning, build commands, obstacle fixes, verification metrics and release procedure required to recreate the entire project from scratch or ship future updates.

**Companion document:** [LIGHTS.md](LIGHTS.md) is the full handbook for editing the light map. Changes per release are in [CHANGELOG.md](../CHANGELOG.md).

---

## 1. Release Lineage & Verified Artifact Ledger (`Bring-Up` → `v0.5.4`)

| Version | Date | Commit (`main`) | GitHub Release Title / Milestone | Builder Kit ZIP Size | Builder Kit SHA-256 | Clean-Room `eboot.bin` Size & SHA-256 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Bring-Up | 2026-12-23 | *(local)* | Initial FW 13.42 RADV/SDL3 bring-up | — | — | `60,791,514 B` (`e67fc3ca0c1ef790fc5d111595cff13ba61caff4c5839ab9085fb5d6def6b0ae`) |
| `v0.1.0` | 2026-12-24 | `ac470a8` (tag `1b7dacbc`) | `v0.1.0 — Initial PlayStation 5 Release & Builder Kit` | `86.4 MiB` | `d1c589d8e8c49ca4395ff952979a4d8b041c6a697d7cf3ed4b056b533833393a` | `60,793,242 B` (`41c640dffbd96cedea3160d340a99aa0bb046b417297822cd602e4298a433a0d`) |
| `v0.2.0` | 2026-12-24 | `e805eeb` | `v0.2.0 — 4× Scale2x World Map & 4K Dashboard Art` | `98.3 MiB` | `bab38d2f3b7007b2cd17b6c3c757544a9735ab9f060bfae552f72c1593a15cf3` | `60,793,242 B` |
| `v0.3.0` | 2026-12-24 | `a69b7b7` | `v0.3.0 — xBRZ 4× Upscaling, HD Cutscenes (FFmpeg) & Steam Connect Fix` | `103.4 MiB` | `4ece7bda3666d541ef57b65552beee0cf7744398ac561bae223536a28f70fbe0` | `68,389,482 B` (`357dd3a090d3c9da9266871c821676ca722115bfb202eea2ab3961af531c5b90`) |
| `v0.4.0` | 2026-12-24 | `1098548` | `v0.4.0 — Built-In Offline Trophies (32 + Platinum), Unlock Chimes & Crash Logger` | `103.4 MiB` (`108,428,765 B`) | `1375fd3d3561fcbbcfee9640d5ace01147d627e7bff4e10956cad8bb4f322da7` | `68,368,554 B` (`3a14ec1249cfef2ac16fe6f32cc44be08a78efc3b95a1027415819cb6c5df295`) |
| *(docs)* | 2026-12-24 | `ffb57e7` | Added 8 4K screenshots to `README.md` | — | — | — |
| `v0.4.1` | 2026-12-25 | `c1f8406` | `v0.4.1 — Warp Trophy Fix & Fatal Crash Logger` | `103.4 MiB` (`108,430,910 B`) | `37cc8039adb9ab3f93f29f292e260847b6d8f7f2eec6761eb8ea21a909ca8af5` | `68,370,666 B` (`7435e3b69b1c862b5a6e119f9d40ff757a3f2ce2ba74e612b28c0707d729d39e`) |
| *(docs)* | 2026-12-25 | `5b2be78` | `README.md` blockquote edit on GitHub | — | — | — |
| `v0.4.2` | 2026-12-25 | `00d951e` | `v0.4.2 — Builder Kit Fixes (Paths with Spaces, Preflight & Tmpfile)` | `103.4 MiB` (`108,431,030 B`) | `a720a81a886627e94b7bc4ee503be77ddfe57e1bea95938227841853e510ae84` | `68,370,666 B` (`82c9c74ae4cc61de631d742a9dfaf612549bab9d68f2e130fca70fef67ef4d3f`) |
| *(docs)* | 2026-12-25 | `d3a8e74` | Reordered/trimmed `README.md` screenshots on GitHub | — | — | — |
| `v0.4.3` | 2026-12-25 | `8898754` | `v0.4.3 — Zero-Install Portable Windows Builder Kit` | **Win:** `157.9 MiB` (`165,523,665 B`)<br>**Linux:** `103.5 MiB` (`108,482,578 B`) | **Win:** `919c35e60cf628624e402d99de74f2e3606af782896e21729aa6daeaad8045d3`<br>**Linux:** `55881715cfe0682bb96bd1b521345ad7b33d22c980ca86a136708543602daaf8` | **Win:** `68,370,666 B` (`d9310c4ac881649ea6f1f1105aee5e3176baa6b8afa599d808b1dede8e0ab22e`)<br>**Linux:** `68,370,666 B` (`82c9c74ae4cc61de631d742a9dfaf612549bab9d68f2e130fca70fef67ef4d3f`) |
| *(docs)* | 2026-12-26 | `b4710a0` → `492cf17` | Clarified `CT.nds` rename (`b4710a0`), replaced README images with 6×2 4K WebP grid in `docs/screenshots/` (`80e746f`), removed Steam Deck mentions (`492cf17`) | — | — | — |
| `v0.4.4` | 2026-12-26 | `8ffe473` | `v0.4.4 — Controls Menu Crash Fix` | **Win:** `157.9 MiB` (`165,524,317 B`)<br>**Linux:** `103.5 MiB` (`108,483,230 B`) | **Win:** `0ae37fee91f1d51d2abc5d8b46f6a60e457b5fcb75dab97b39a08a266e995a8a`<br>**Linux:** `3d931fe65d061c37e4d960e102dc010419bce1a130f41f4cf516c20fb0600f05` | **Win:** `68,371,242 B` (`a749b2504fdf63a6d1885b707a6f8f982317ca96085282a61c859544687e24dc`)<br>**Linux:** `68,371,242 B` (`750b4856db12a55e6c42d03861fbf6a6eb32f77671ef6466d3a64992427fa256`) |
| *(canceled)* | 2026-12-27 | `748a401` *(pruned)* | `dev/v0.4.5-gpu` experiment (SDL 3.4.20 `SDL_GPU`, post-blit 4K CAS, 6-thread xBRZ, DualSense lightbar). Abandoned because 2× speed button ran too fast; rolled back to `8ffe473` (dev `eboot.bin` `68,371,290 B`, SHA-256 `e6cd8cc2f72a5c72ed0fb72dc3f2b7a12a585b9810b9b1e9d1dfcad499fbf904`), never released, branch deleted & GC-pruned `2026-12-28`. | — | — | — |
| `v0.5.0` | 2026-12-28 | `f4a7be1` | `v0.5.0 — 4K Binary HD Pack Streamer & Dual-Index Live-Palette Engine` | **Win:** `157.9 MiB` (`165,527,194 B`)<br>**Linux:** `103.5 MiB` (`108,486,107 B`) | **Win:** `708915d18a5a41d8952d2f885f4b4696c896de08dff43f6ab34b4231095cd371`<br>**Linux:** `c56464a25edc279b4a9a519ff9998e7fa300de188d07cd6f052da84aee424a19` | **Win:** `68,374,010 B` (`4ea4a6faa0ef678e95b820158ed96dc1465f611518c539156daa1afb45be394b`, `109.8s`)<br>**Linux:** `68,374,010 B` (`e4d4b3f956fa24e54bb64aa2886d34f10980b657f9bd957f52cc6f377c379fca`) |
| `v0.5.1` | 2026-12-28 | `cde659d` | `v0.5.1 — Dual-Layer HD Alpha-Blending, Curated 4K Defaults & OLED Profile` | **Win:** `157.9 MiB` (`165,532,071 B`)<br>**Linux:** `103.5 MiB` (`108,490,984 B`) | **Win:** `806e69ae15859ea703c85af6f9d82e39085894b260d359e55d65297e8128c730`<br>**Linux:** `e56dc648b76ac95796106295c4fdd8b7da1452c7d29aef15962776d53019833c` | **Win:** `68,379,402 B` (`3c5cc341610a3dc17708b24688a7ae0122b79fa7f9ae25c029cb6e8ec56367a3`, `105.7s`)<br>**Linux:** `68,379,402 B` (`b22354897686a375ed26f3a4c478452c5b7aa902251a6c088363dbecbecab945`, `138s`) |
| `v0.5.2` | 2026-12-29 | `3a165b6` | `v0.5.2 — Layer-Aware HD-2D Lite Lighting & Opaque Tile Pinhole Fix` | **Win:** `157.9 MiB` (`165,564,325 B`)<br>**Linux:** `103.5 MiB` (`108,523,238 B`) | **Win:** `d183ba157e00012bb28f6f51309b7edac53acaf0e88ec84a1ed0510fd5cda747`<br>**Linux:** `8267389d0ecae2e818caea41e0ad295182402b99a6bd54053597b89efdc80c4c` | **Win:** `68,428,170 B` (`f5d47ef49fe932e070807ba080b74dad89eeb31b747331712e7422d0ba5da9e3`, `110.6s`)<br>**Linux:** `68,428,170 B` (`cefa9800da7c4a3f4645ff09a2f8874c2b7b1c8cfca506dea2e4677c19ba2d28`, `133s`) |
| `v0.5.3` | 2026-12-31 | `547816f` | `v0.5.3 — Full-Game HD-2D Light Map` | **Win:** `158.0 MiB` (`165,631,754 B`)<br>**Linux:** `103.6 MiB` (`108,590,685 B`) | **Win:** `51f923961470b2ea3b2f23ef4e9ef9cfe0f5b4dc85978dec9d52a22936a66db6`<br>**Linux:** `25d4af7e1a61abed055e735a1f761c5c2c32597f24980fe01b331acd772db8e5` | **Win:** `68,462,522 B` (`317eab6e017d20485e424b825ae4bdc694e1c347dce56843ffdfa4e9ff69da29`, `182s`)<br>**Linux:** `68,462,522 B` (`c595ec5618270ffa09f35baac3d58ad5900ce668971a5fb87cbe023e94f39c21`, `183s`) |
| **`v0.5.4`** | **2026-12-31** | **`1ee93c8`** (tag `7b1b3fb4`) | **`v0.5.4: HD-2D Effects Pass`** | **Win:** `158.0 MiB` (`165,661,745 B`)<br>**Linux:** `103.6 MiB` (`108,620,676 B`) | **Win:** `2577e782ffec735fb30f42c74686173a8f72050974cdf03f7bf5db5b53efb655`<br>**Linux:** `4f95be351c2666aeb5b8aaa3d68ebb5dd350d78817ac9f50c741e1899613fe07` | **Win:** `68,490,682 B` (`6586fda45aa5ac488422b2b4bb39267c70ce807949586e695d0ab40ad0608308`, `140.7s`)<br>**Linux:** `68,490,682 B` (`97de7dda052c41a70ca15f72d9e37e564f4e9b19d5179f3df0366bf058254388`, `141s`) |

- **Live Repository:** `https://github.com/saltentrepreneur8534/PS5_EggOfTime` — **Private**. Release commit `1ee93c8dfed3f9431ef9924c8ad3384a351d0927` on `main` (fast-forward merge of `dev/v0.5.4-effects`); annotated tag `v0.5.4`, tag object `7b1b3fb48953e1dbaab36bcf7e837f66a2db0c2e`. `78` tracked files (`77` at `v0.5.3`; new is `ps5/tools/kit-paths.py`). Documentation commits after it do not move the tag. Git identity `SaltEntrepreneur8534 <SaltEntrepreneur8534@users.noreply.github.com>`.
- **Latest Release URL:** `https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases/tag/v0.5.4`. Both ZIPs are live, and GitHub's own size and SHA-256 for each match the table above.
- **Clean-room builds (`v0.5.4`):** Windows native `cmd.exe` in a folder path with spaces (zero WSL2), Linux isolated in `/tmp`, both run at the same time on one PC. Both `eboot.bin` files have the same size but different hashes, as in every release with two kits. The `lights.txt` in both results is byte for byte `ps5/lights.txt`.
- **Local dev `eboot.bin` (`v0.5.4` runtime):** `~/ps5-recomp/PS5_EggOfTime/dist/PPSA99395/eboot.bin`, `68,490,682 B`, SHA-256 `01ea91cb0b65284b86db67752322c866c246a4b16a1fb6f0a5eb021fc1c814dc` (the same size as the kits' builds). `lights.txt` beside it: `82,111 B`, SHA-256 `93ba2d38a28f564fc809de7c0f2918bc4a6b61ee2c0424ac9bee817bf6959b09`, the same as `ps5/lights.txt`.
- **Distribution License:** `GPL-3.0-or-later` (linking `GPL-3.0` `PS5_Vulkan` / `PS5_PayloadSDK` / `xBRZ`, `LGPL-2.1` FFmpeg, `MIT` `egg-of-time` / Mesa / `dsd`, `Zlib` SDL3 / zlib, `SIL OFL 1.1` fonts, plus `Apache-2.0 with LLVM Exception` / `ISC`, `MIT / BSD-3-Clause` MinGW-w64 winpthreads, and `PSF License 2.0` for bundled Windows Builder Kit host tools). `v0.5.0` to `v0.5.4` added no new third-party runtime libraries; all **12 license files** live in `licenses/` and auto-copy into `dist/PPSA99395/licenses/`.

---

## 2. Environment, Hardware & Exact Dependency Pins

### Host Build Environment (Windows 11 Pro + WSL2 Ubuntu)
- **Machine:** x64 PC with 64 GB RAM, Windows 11 Pro 64-bit, WSL2 Ubuntu 24.04 (workspace root `~/ps5-recomp/`).
- **Host Packages:** `clang`, `lld-18`, `lld`, `llvm` (`/usr/lib/llvm-18/bin/{ld.lld,llvm-nm}`), `g++-mingw-w64-x86-64` (developer-only cross-compiler for `ps5-native-tool.exe`), `python3`, `ninja-build`, `cmake`, `nasm` (FFmpeg Zen 2 AVX2 assembly), `unzip`, `gh` CLI (`2.45.0`), and Meson `1.13.1` in `$HOME/.local/bin`.
- **Clipboard Execution Helper (`~/.bashrc`):** Prevents Windows Terminal / WSL2 paste truncation past ~1.5 KB. Always keep scripts strictly 7-bit ASCII and emit UTF-8 symbols (`—`, `×`, `→`, `John Törnblom`, `Martin Storsjö`) via Python `\uXXXX` escapes (because PowerShell's default codepage mangles raw Unicode on clipboard pipe), set `GIT_PAGER=cat` / `--no-pager`, and append `</dev/null` on any Windows `.exe` launched inside `cliprun` so WSL2 interop cannot drain piped stdin:

```bash
cliprun() { powershell.exe -NoProfile -Command "Get-Clipboard -Raw" | tr -d "\r" | bash -e; }
```

### Target PS5 Stack
- **Console:** Launch Disc Edition PlayStation 5, Firmware `13.42`.
- **Exploit / Loader Chain:** `Y2JB` → `kstuff` / `kstuff-lite` (`v1.11+`) → `elfldr` (`0.28`) → `ShadowMountPlus` (`v1.7beta11`, web UI on port `10101`) → `PS5Upload` (`v14.0.3`, File Explorer mode only; never *Stream & Install*).
- **PS5Upload Remote Play:** `1080p`, `60 fps`, `H.264` (avoids HEVC decode freeze), Graphics card (`auto`), Bitrate: Auto (`15 Mbps`), Sharpening/upscaling: `Off` (prevents double-scaling over native `xBRZ 4x` or 4× HD packs).
- **Sandbox Storage Contract:**
  - Read-only title & ROM: `/data/homebrew/PPSA99395/` (mounted as `/app0/`).
  - Writable saves, quick states, auto-resume, trophies, settings, mods (`hd_pack.bin` + fonts), Steam assets & logs: `/data/eggoftime/` (requires ShadowMountPlus `[FAKELIB]` grafting `/data -> /mnt/sandbox/PPSA99395_000/data`).

### Component & Upstream Pin Table

| Component | Local Path | Exact Source / Commit / Verification | Purpose |
| :--- | :--- | :--- | :--- |
| **Game Upstream** | `~/ps5-recomp/egg-of-time` | `power-pudu/egg-of-time` `v1.9.0` (`fa13b7b36de32922f51ed89dcbaac2f67669fa91`), branch `ps5-port` | Static ARM9-to-C11 recompiler (`dsd` + `recomp.py`), C11/SDL3 DS runtime, single-screen engine, local achievements, `gfx_mod`/`gfx_font` mod pipeline |
| **PS5 Vulkan / SDK** | `~/ps5-recomp/PS5_Vulkan` | `mihawk-99/PS5_Vulkan` commit `7f492b4`; Payload SDK `v0.42` fork `b83202be73e930050e00de0f1b4d9ec46c0391bf`; pinned `zlib 1.3.2` (`zlib-1.3.2.tar.gz`) | Cross-compiler wrappers, `radv-link.sh`, `app_crt.cpp`, `ps5-pie-unwind.ld`, AGC stubs, direct-memory heap/thread wraps |
| **RADV Static Driver** | `PS5_Vulkan/.deps/native/radv-release/lib/libvulkan_radeon.ps5.a` | `261 MB`, Mesa `26.2.0` (`1ba9874f478657ccf6da72ce55f0260164cc0bd0`), `-Dradv-winsys=ps5`, `b_ndebug=true` | In-process PS5 Vulkan 1.3 driver over `libSceAgc` / `libSceAgcDriver` |
| **Clean-Room Runtime** | `PS5_Vulkan/runtime/libc.prx` | `1,284,674 B`, SHA-256 `e6ff45d16adf687855cc3b33b0c8a4132b6504360b221e0a34c7e99fb3ba0036` | Open-source PS5 libc compatibility PRX (from `ps5-native-app-boilerplate`) |
| **Linux ELF-to-SELF Tool** | `PS5_Vulkan/build/host/ps5-native-tool` | Copied from `PS5_Vulkan/build/runtime-shim/ps5-native-tool` (`212 KB`) | Links PIE ELF against PS5 stubs (`--module-sdk 0x02000009 --companion-sdk 0x08050001`) and signs fake SELF (`0x1D3D154F`) |
| **Windows ELF-to-SELF Tool** | `PS5_EggOfTime/.deps/win-tools/ps5-native-tool.exe` | Cross-compiled C++20 from `PS5_Vulkan/tooling/native/*.cpp` + static `zlib-1.3.2` via `x86_64-w64-mingw32-g++` (`-static`, stripped, `1.3 MB`, stock `KERNEL32.dll`/`msvcrt.dll` only) | Standalone native Windows PS5 ELF converter & FSELF signer for zero-WSL2 Windows Builder Kit |
| **Windows `dsd.exe`** | `PS5_EggOfTime/.deps/win-tools/dsd.exe` | `AetiasHax/ds-decomp` `v0.12.1` (`dsd-windows-x86_64.exe`), paired with `vcruntime140.dll` from embeddable Python | Native Windows DS ROM extractor matching Linux `dsd 0.12.1` with no VC++ Redistributable install |
| **Windows Embeddable Python** | `PS5_EggOfTime/.deps/win-tools/python/` | `python-3.13.13-embed-amd64.zip` (PSF License 2.0) | Zero-install portable Python `3.13.13` runtime executing `recomp.py` and `build.py` (`python.exe -I`) |
| **Windows Portable LLVM 18** | `PS5_EggOfTime/.deps/win-tools/llvm/` | Stripped from `mstorsjo/llvm-mingw` `llvm-mingw-20240619-ucrt-x86_64.zip` (`clang-18.exe`, `ld.lld.exe`, `llvm-nm.exe`, `libLLVM-18.dll`, `libclang-cpp.dll`, `libc++.dll`, `libwinpthread-1.dll`, `libunwind.dll`, `lib/clang/18/include/`) | Exact LLVM `18.1.8` UCRT-only cross-compiler/linker matching PS5 SDK & RADV (`~45.3 MiB` compressed) |
| **PS5 SDL3 Platform Layer** | `PS5_EggOfTime/ps5/{sdl,src,stubs,patches/sdl.patch}` | Sourced from `griches/PS5_DevilutionX` | Native PS5 SDL3 video (`VK_KHR_display` + RADV), audio (`libSceAudioOut` 48 kHz S16LE), joystick (`libScePad` DualSense), keyboard/mouse |
| **Patched SDL3** | `PS5_EggOfTime/.deps/SDL` | `libsdl-org/SDL` tag `release-3.4.10` (`8e37db5e797b6167f3a00d697d816a684bd259c7`) + `ps5/patches/sdl.patch` | Static `libSDL3.a` with `SDL_UNIX_CONSOLE_BUILD=ON` and PS5 drivers |
| **Light Map (`v0.5.4`)** | `PS5_EggOfTime/ps5/{lights.txt,src/ps5_lightmap.*}` | Own code and data; `lights.txt` `82,111 B`, SHA-256 `93ba2d38a28f564fc809de7c0f2918bc4a6b61ee2c0424ac9bee817bf6959b09` | Which texels give off light, and how |
| **FFmpeg `8.1.4`** | `PS5_EggOfTime/.deps/ffmpeg-ps5` | `ffmpeg-8.1.4.tar.xz` (SHA-256 `8155bdaf6640bfcec206d543a152832d1737a225eb64edf7d9e4f912f0f04bac`), `LGPL-2.1` | Static Zen 2 AVX2/SSE4.2 libs (`16.4 MB` total) enabling `EGG_MEDIA=ON` (MP4/Steam cutscenes & custom music/SFX mods) |
| **xBRZ `1.9`** | `PS5_EggOfTime/.deps/xbrz-ps5` | `xBRZ_1.9.zip` (SHA-256 `b2dff73b3abd24a18a7cde78d5ff5ed8f0922296dce6ed734dce2264cd0a0fc9`), `GPL-3.0` | Static `libxbrz.a` (`1.3 MB`) with `ABGR8888` pixel helpers and 4-thread Zen 2 pthread pool |
| **Dashboard Assets** | `PS5_EggOfTime/ps5/sce_sys/` | `param.json` (`856 B`), `icon0.png` (`512×512` RGBA PNG, `738,824 B`), `pic0.dds` & `pic1.dds` (`3840×2160` DX10 `BC7_UNORM`, `8,294,548 B` each) | Logo-free PS5 home-screen tile, background, and splash art |
| **Supported ROMs** | Supplied by end user (`CT.nds`) | SHA-1: USA `YQUE` `11f9e8204e484eab42181b210c9f214584be75bf`; EUR `YQUP` `a6c69d789a6f2e31b27fba950423bea3c2f30a37`; JPN `YQUJ` `afc91a3f1f6c1bd02845b76416239e4dabfae19f` | Verified legally dumped ROMs (never included in repo or Builder Kits) |

---

## 3. Core Architecture & Technical Design (`v0.1.0` → `v0.5.4`)

### A. Static Recompilation, Linking & Builder Kit Foundation (`v0.1.0` → `v0.4.4`)
1. **No JIT Needed (Pure Zen 2 Static Recompilation):** `power-pudu/egg-of-time` compiles the DS ARM9 executable + 19 overlays into 50–52 C11 source files (`gen/*.c`), and `runtime/third_party/minicoro.h` automatically picks `MCO_USE_ASM` on `x86_64` for pure assembly coroutines with zero OS fiber/ucontext syscalls.
2. **Static Game Module Linking:** Desktop builds compile `eggoftime_game` as a runtime-loaded `.so`/`.dll`. On PS5 (`if(PS5)`), `eggoftime_game` builds as a CMake `OBJECT` library linked straight into `eboot.bin`, `RT_API` expands empty, and `rt_game_load()` binds directly to `extern const RtGame egg_game;`.
3. **Constructor Ordering (`cc-init-array.sh` & `build-win.py`):** Clang's PS5 target emits `.ctors` in reverse order and rejects `-fuse-init-array`, whereas `PS5_Vulkan`'s `app_crt.cpp` walks `.init_array` forward. Both `cc-init-array.sh` (Linux) and `compile_one_c()` in `build-win.py` (Windows) intercept `-c` compiles via `-###`, strip `"-fno-use-init-array"`, and invoke `-cc1` directly so C++ static initializers (RADV/Mesa/xBRZ) run in source order.
4. **Two-Pass Weak-Symbol Zeroing & Null-Import Guard (`link-title.sh` & `build-win.py`):**
  - `libvulkan_radeon.ps5.a` emits ~6,700 `WEAK DEFAULT UND` Mesa dispatch entries. LLVM 18 `ld.lld` keeps undefined weak symbols dynamic in `-pie` and lacks GNU ld's `-z nodynamic-undefined-weak`, causing `ps5-native-tool` (`sce_module_writer.cpp:710`) to reject any `.dynsym` entry missing from PS5 stubs.
  - Pass 1 links `llvm-pie.elf`, extracts every weak undefined (`w`) symbol absent from PS5 SDK + custom `.so` stubs, generates `weak-zero.rsp` (`--defsym=<sym>=0`) and `weak-local.map` (`local:`), and Pass 2 re-links so all ~6,700 placeholders resolve statically to `NULL` and vanish from `.dynsym` (`0` weak undefs).
  - Any strong undefined (`U`) symbol exported only by `libkernel_sys.so` or `libScePosixForWebKit.so` aborts the link unless bound to `ps5dl_<sym>` in `ps5/src/shims.c`.
5. **CPU-Accelerated 4-Thread xBRZ Over RADV 2D:** Because RetroArch's OpenGL shader pipeline is unavailable on PS5's Vulkan 2D renderer, Zenju's `xBRZ 1.9` is cross-compiled natively for Zen 2 with an `ABGR8888`-corrected color model and a persistent 4-thread pthread pool (`kWorkers = 3` + calling thread) for sharp 4× sprites, UI, and single-screen world map rendering.
6. **Clean-Room Builder Kit Split:** All `71` prebuilt `runtime/*.o` objects have zero dependencies on `gen/` (verified via `ninja -C build/game -t deps`), and `recomp.py --no-comments` requires zero Python pip packages (omits `capstone`). End users drop their own `CT.nds` into either kit and build a signed `dist/PPSA99395/` locally in ~2 minutes.
7. **Zero-Install Portable Windows Builder Kit (`v0.4.3+`):** `package-windows-kit.sh` prebundles static non-ROM boilerplate (`app_crt.o`, `libSceAgc.so`, `libSceAgcDriver.so`, `libSceMouse.so`, `libclang_rt.builtins-x86_64.a`) alongside portable `dsd.exe` (+ `vcruntime140.dll`), embeddable Python `3.13.13`, stripped UCRT `llvm-mingw 18.1.8` (including `MinGW-w64-winpthreads` `SOURCE.txt` provenance), and static MinGW-compiled `ps5-native-tool.exe`. `build.cmd` invokes `"%~dp0toolchain\python\python.exe" -I "%~dp0build.py" %*`, running `build-win.py` with `ThreadPoolExecutor` parallel C11 compilation, exact 1:1 `radv-link.sh`/`link-title.sh` parity (`17` `--wrap` names, `80` static + `6` optional `PS5_DEFSYM` entries, `16` `SHIMS`), POSIX-quoted `@rsp` response files, `libc.prx` SHA-256 checks, and native space-in-path support, achieving exact byte-for-byte `eboot.bin` size parity with Linux (`68,374,010 B` in `v0.5.0`).

### B. `v0.5.0` 4K Binary HD Pack Streamer, Dual-Index Live-Palette Engine & Bold TrueType Fonts
8. **Binary Container Format (`EGGHD01`, v1 static RGBA / v2 Dual-Index Live-Palette):**
  - **Header (64 B):** `magic="EGGHD01\0"`, `version` (`1` or `2`), `count`, `max_scale=4`, `data_offset` (4 KiB aligned), `tile_bytes=4096`, `reserved=0`, `sha256[32]` (payload digest).
  - **Index (`count × 80 B`):** `uint64_t hash` (64-bit FNV-1a: `1469598103934665603ULL ^ bpp8`, prime `1099511628211ULL`), `uint8_t bytes[64]` (native tile key), `bpp8`, `scale`, `indexed` (`2` for Dual-Index Live-Palette), `pad`, `uint32_t data_idx`. Entry count stays safely below `BUTTON_ART_TILES = 0x300000` and `GFXFONT_TILES = 0x400000`.
  - **Data Blocks (`4,096 B` each = `32×32` `uint32_t`):** In v2 (`indexed = 2`), each texel `d` is `0` (transparent) or `idx0 | (idx1 << 8) | (w << 16)` with blend weight `w` in `0..16`.
9. **128 MiB Clock-LRU NVMe Streamer (`runtime/gfx_mod.c`):**
  - `PACK_CACHE_SLOTS = 32768` (`128 MiB` fixed page-aligned pool + `~5.24 MiB` index = `~133.24 MiB` total RAM, safely inside `param.json`'s `1 GiB` cap compared to `748+ MiB` for loose 4× PNG packs).
  - Lock-free atomic `cache_slot` fast path across `display.c`'s 7 concurrent compositing threads (`HD_WORKERS = 6` + main); cache misses lock `SDL_Mutex`, run 2-pass Clock-LRU eviction, and issue a single 4 KiB `pread()` off PS5 NVMe with zero runtime `malloc`/`free` churn.
  - When `/data/eggoftime/mods/graphics/hd_pack.bin` loads (`pack_active = 1`, `< 5 ms` boot; `2 ms` observed on PS5), loose `sheets/`/`frames/`/`screens/` directory scanning is skipped automatically while `fonts/` and `steam/` stay active. Falls back cleanly to loose PNGs when `hd_pack.bin` is absent.
10. **Dual-Index Live-Palette Compositor (`runtime/display.c:compose_rows`):**
  - `if (t->indexed == 2)` resolves `c0 = rgb555(pal[d & 0xFF])` and `c1 = rgb555(pal[(d >> 8) & 0xFF])` and blends them via 17-step SWAR arithmetic (`(c0 * (16 - w) + c1 * w + 8) >> 4`) before `hd_mix()`.
  - Preserves smooth AI-upscaled anti-aliased edges while restoring 100% live DS palette lookups across all 144 multi-palette shared `Map/Bg` sheets (e.g., End of Time `Bg_0169` shared with Death Peak/Frozen Cliffs), `Bg_0007` drifting void mist (shared across 29 palettes), screen fades, animated Save Points/Time Gates, and palette-swapped enemies.
11. **Clean-Room Host Packing & Conversion CLI (`ps5/tools/`):**
  - `ps5/tools/pack_hd.py`: Portable multi-process Python packer replicating `gfx_mod.c`'s exact FNV-1a native-tile hashing, `sheets/`/`frames/`/`screens/` layout resolution, lexicographical last-writer-wins precedence, block deduplication, and SHA-256 stamping (`--rom`, `--src`, `--out`, `--scale`, `--workers`, `--manifest`, `--stamp-sha256`).
  - `ps5/tools/convert_hd_livepal.c`: Portable 8-thread C converter projecting v1 static-RGBA packs into v2 Dual-Index Live-Palette (`indexed = 2`) with FNV block deduplication.
12. **4K Bold TrueType UI/Dialogue Font Tuning (`runtime/gfx_font.c` metrics):**
  - Stock `msg/big/msgcmn.fnt` (`height = 10`, cap height `6 px`) and `msg/small/msgcmn.fnt` (`height = 8`, cap height `5–6 px`) use pure-white `v1` glyph pixels. `gfx_font.c` scales TTF fonts by `letter_px(f) / (ascent - descent)`, defaulting to `height - 2` (`8.0` / `6.0`). Regular thin fonts with tall vertical padding (like `segoeui.ttf`, `cap/em = 0.526`) shrink to `3.15–4.2 px` caps and get washed out by the 4-texel drop shadow.
  - Using a bold sans-serif such as **`arialbd.ttf`** (`cap/em = 0.641`) with `font.ini` (`size = 9.5` in `msg/big/font.ini`, `size = 7.5` in `msg/small/font.ini`) produces crisp, pure-white 4K text with no clipping in Equipment or dialogue boxes (`arialnb.ttf` is an available narrow backup if tighter columns ever clip). Keep only **one** `.ttf` per folder (`gfx_mod.c` loads alphabetically, last file wins) and leave **System Settings → Big / Small font size** on default (`Auto`/unset) so `font.ini` applies.

### C. `v0.5.1` Dual-Layer HD Alpha-Blending, Curated 4K Defaults, `OLED` Profile & Full-Game Pack Pipeline
13. **Dual-Layer HD Alpha-Blending (`runtime/video.h`, `runtime/video.c`, `runtime/display.c`):**
  - Extended `VideoHd` by 4 bytes (`tile2`, `pal2`, `weight2`; ~4.8 MiB across frame buffers). In `mix_strip()` and `render_engine_line_ref()`, whenever `blended == 1`, both `layer[0]` and `layer[1]` preserve their HD tile keys and blend weights (`weight`, `weight2`); if only `layer[1]` has HD art, it is promoted into `tile` with `added = blend(col[0], 0, weight, 0)`.
  - `compose_rows()` in `runtime/display.c` samples both HD tiles per texel via `sample_hd_texel()` and blends them via `hd_mix2()`, restoring full 4× HD rooms beneath 2300 AD dome fog (Proto/Arris/Trann/Keeper's Domes), Death Peak snow, End of Time white transport pillars, and water ripples.
14. **Curated 4K PS5 Defaults, `cfgver = 2` Migration, `Auto` Filter Coupling & `OLED` Profile (`runtime/display.c`, `runtime/gfx_mod.{h,c}`):**
  - `#ifdef EGG_PS5` defaults lock in `SET_RESOLUTION = 11` (`RES_MAX`), `SET_ASPECT = ASPECT_16_9`, `SET_ZOOM = 3` (`77%`), `SET_ZOOM_UI = 0` (`Smaller`), `SET_FRAMERATE = 1` (`60`), `SET_FRAMESKIP = 0` (`Off`), `SET_FILTER = FILTER_AUTO`, and `SET_COLOR = 1` (`SNES light`).
  - `eggoftime.ini` parser (`display.c:514`) matches lowercase `[a-z]` keys only, so migration uses `cfgver = 2` (letters only) to upgrade pre-`v0.5.1` ini files once while keeping later user edits.
  - `active_filter()` resolves `FILTER_AUTO` dynamically via `gfxmod_pack_active()`: **`FILTER_SHARP`** when `hd_pack.bin` is active (zero xBRZ double-filtering, full-screen 4K framing, linear downscaling from `11x` without `FILTER_PIXEL`'s integer letterboxing or nearest-neighbor shimmer), falling back to **`FILTER_XBRZ`** when absent.
  - Added `SET_COLOR = 4` (**`OLED`**) using a monotonic 256-entry `gamma_lut[]` (`lut[0]=0`, lifted shadow toe `0.94` exponent below `15%`, `1.16` midtone contrast, soft highlight roll-off to `1.04` above `75%`, `lut[255]=255`), applied at zero extra CPU cost across native, xBRZ, clouds, and HD tiles.
  - `display_setting_shown()` hides desktop/mobile-only toggles (`SET_DISCORD`, `SET_WINDOW`, `SET_SECOND`, `SET_FRAMESKIP`, `SET_VSYNC`, `SET_SHADER`) on PS5.
15. **Opt-In VRAM Tile-Miss Logger (`runtime/gfx_mod.c`) & `pack_hd.py` Precedence Fix:**
  - Setting `EGG_LOG_MISSES=1` in `/data/eggoftime/env.txt` activates a 16,384-slot deduplicating miss logger writing 80-byte `(hash, bytes[64], bpp8)` records to `/data/eggoftime/tile_misses.bin` (zero overhead when off).
  - Fixed `ps5/tools/pack_hd.py` last-writer-wins walk order from `frames/ -> screens/ -> sheets/` to **`sheets/ -> screens/ -> frames/`** and added a synthetic fallback palette whenever `palette_for()` returns `None`.

### D. `v0.5.2` Layer-Aware HD-2D Lite Lighting (RADV) & Opaque-Tile Pinhole Seal
16. **Zero-Stall SDL3 Vulkan Custom-Pass Interop (`ps5/patches/sdl.patch` `11,882 B`, `ps5/src/ps5_vk_interop.h`):**
  - Exposes `SDL_PS5_VulkanBeginCustomPass()` / `SDL_PS5_VulkanEndCustomPass()` inside `SDL_render_vulkan.c`, flushing SDL's queue and recording custom Vulkan passes directly into SDL's active command buffer while keeping `currentVertexBuffer` intact (only invalidating `currentPipelineState`, `viewportDirty`, and `cliprectDirty`).
17. **6-Pass RADV HD-2D Lite Post-Processor (`ps5/src/ps5_hd2d.{h,c}`, `ps5/shaders/hd2d_*.{vert,frag}`, `ps5/src/ps5_hd2d_spv.h`):**
  - Executes 6 fragment passes (`Emissive Extract W/4 -> Kawase Down W/8 -> Kawase Down W/16 -> Additive Kawase Up W/8 -> Additive Kawase Up W/4 -> Final Composite`) using RGBA16F bloom targets, `HD2D_MAX_FRAMES = 4` descriptor rings, and precompiled `spirv-val --target-env vulkan1.0` SPIR-V headers (zero `glslc` dependency in Builder Kits).
  - Strict hardware layer masking (`runtime/video.{h,c}`): `mr = 255` for DS alpha-blended layers, 3D engine, and brightness effects; `mr = 0` for all opaque sprites (preventing character/NPC self-glow); `mr = 64, mg = 255` for opaque World BGs (Sobel relief + all-channel `min_rgb` pure-white sunlit window gate); `mb = 255` for in-frame UI protection. HUD, battle UI, minimap, System Settings, and trophy popups render crisp and unbloomed after HD-2D compositing.
  - ROM Overlay 12 era reader (`runtime/discord_presence.{h,c}`, `runtime/sched.c`) maps End of Time (`area == 0x5c`) and Spekkio's room (`area == 0x5d`) to `0x2C`. Live `Picture` menu controls (`hdlighting`: Off / Subtle [default] / Rich / Custom + `hdbloom`, `hdrelief`, `hdtilt`, `hdera`) use pure `[a-z]` keys compatible with `cfgver = 2`; `Graphics filter = Auto` remains untouched.
18. **Automatic Opaque-Tile Pinhole Seal (`runtime/gfx_mod.{h,c}`, `runtime/display.c`):**
  - Computes `GfxHdTile.opaque` from native 8×8 DS tile bytes (`tile_is_opaque()`, zero index-0 pixels) when `hd_pack.bin` loads. In `compose_rows()`, transparent AI-upscaled corner texels (`!d`) on opaque tiles fall back to the native pixel instead of `below`, eliminating repeating lower-layer portal pinholes in black room borders across all existing HD packs.

### E. `v0.5.3` Full-Game HD-2D Light Map, Haze Engine & Live Reload
Full handbook: [LIGHTS.md](LIGHTS.md). What was tagged where, and why: Section 7A.

19. **Tagged lights, nothing guessed (`ps5/src/ps5_lightmap.{h,c}`, `ps5/lights.txt`):**
  - `lights.txt` names **texels of native DS tiles** by the tile's 64-bit FNV-1a hash (the key `hd_pack.bin` uses), so one tag holds for xBRZ 4x and every HD pack, and the file carries no game data. A texel no tag names never lights.
  - Line types: `tile <hash> <4|8> <texel mask> <kind> [loc=...]`, `light <kind> [like=...] [settings]`, `room <loc> ambient=...`. Six kinds are built in (`flame`, `lamp`, `litwindow`, `sunwindow`, `neon`, `magic`); the shipped file adds 53. No `room` line ships.
  - A tagged texel does two separate things: it **blooms** (`glow`; per texel, any number) and it is **part of a light** (`pool`, `radius`, `haze`, `dim`) that falls on floor, walls and characters (at most 64 at once).
  - `lm_tile()` / `lm_light_at()` are called from the hooks in `runtime/video.c`; `dp_ps5_update_era()` reports the room by `lm_set_location()` for `loc=`. Light-map-only tiles are numbered from `LM_SRC_BASE = 0x800000`, above the HD art's; a tile that is both is bound to its HD number.
20. **One mask atlas, no extra pass (`lm_build_atlas()`, `ps5/shaders/hd2d_atlas.glsl`):** the post-processor's mask texture grew from `504×248` to `504×620`:
  - rows `0–247`: the layer mask (R emissive, G relief, B UI);
  - rows `248–495`: tagged texels (tint × `glow` / 4);
  - rows `496–619`, at half size: **left** the cast light, `sqrt(light / 4)`; **right** the **haze**, `sqrt(light)` in RGB, and in alpha the share of the light that must keep off black (`solid`).
  - `hd2d_extract.frag` blooms tagged texels without a brightness threshold. `hd2d_composite.frag` multiplies the scene by (`dim` + cast light), turns the BG relief toward the light, then adds bloom, haze and the era grade. Cast light multiplies, so it cannot brighten pure black; bloom and haze are added and can.
  - Haze gives a `pool` light a halo (`reach` sets its size) and a `shaft` slanted rays that start below the panes. `find_air()` keeps it out of the flat dark outside a room.
  - Strength per preset, cast light / dimming: Subtle `0.70` / `0.60`, Rich `1.20` / `1.0`. All shipped values were judged in **Subtle**.
21. **Loading & live reload (`lm_poll()`):** built-in kinds, then `lights.txt` beside `eboot.bin`, then `/data/eggoftime/mods/lights/lights.txt` over it. The last matching line wins, so the player's file overrides the shipped one. While **System Settings → Picture → Light tools** is on `Show lights` or `Capture rooms`, a changed player file is read again in about two seconds; with `Off` it is read at the next start. The folder is created by `ps5/src/startup.c`.
  - `Show lights` paints what counts as light. `Capture rooms` saves `/data/eggoftime/light_captures/*.elc` (at most 200 a run) for the offline page `ps5/tools/light_tagger.html`. Captures hold game pictures and are never shared or committed.
22. **Grouping, `grow()` and `track()`:** the picture is cut into `4×4` cells; touching cells of one kind, corners included, are merged into one light, and light falls from the **bounding box**, not the shape. A lava lake is one box, so big lights stay weak (`lava`: `glow=0.04 pool=0.45 haze=0`). `track()` follows a light if it moved less than 18 pixels since the last frame; otherwise it fades in anew.
23. **Hard limits and guards:**

| Limit or guard | What happens | Rule |
| :--- | :--- | :--- |
| **8 rooms** in one `loc=` | A longer line is left out whole, dark in every room it names | Repeat the line; `tag.py` splits by itself |
| **`radius` 4–300** (and every other range) | The `light` line is left out, and with a new kind all its tiles | Holds for kinds that give no light too: `unlit` has `radius=4`, not 0 |
| **`pool` above 0 beside black** | With `pool=0` no guard exists, and bloom spills onto the void whatever `solid` says | `solid=1`, `pool` about 0.15–0.2 or more, `radius` wider than the bloom |
| Exception: `thruster` (0x16E) | `pool=0` on purpose | It stands before a bright sky, and cast light stained the clouds |
| Exception: `festoon` (0x051) | `pool=0 solid=0` on purpose (`pool=0.02` in `v0.5.3`) | Hundreds of bulbs: `solid=1` guarded only those near the top 64. No void was seen in 0x051 |
| **64 cast lights** at once (`LIGHTS_MAX`), found from the top down | The rest bloom, but cast and dim nothing | For crowds let `glow` do the work |
| **`RECOLOR`** in `tag.py` | A known light in other colours takes only the old kind's texels | Keeps drifting mist and walls untagged (0x288) |
| **`SKIP`** in `tag.py` | Five tiles are never tagged: two of Crono's, three of fireplace logs also painted under cooking pots | Run `where.py` after tagging |
| Lines under 512 characters, kind names up to 23, 254 kinds, a kind defined above its tiles | The line is left out and named in the log | The game's log must not say `(some lines left out)` |

24. **Shipping it:** `link-title.sh` and `build-win.py` copy `lights.txt` beside `eboot.bin`, and `build.sh` checks on every run that the copy is current. `deploy.sh` uploads with `--always eboot.bin --always lights.txt`, because the uploader skips files whose size has not changed. Both kits carry `ps5/lights.txt`, `LIGHTS.md` and `light_tagger.html`; the packagers refuse a `lights.txt` without tags, room captures (`*.elc`) and the development PC's tagging scripts.
25. **Also changed in the renderer:** fog, clouds and shadows no longer count as light or flatten the relief under them; the party's mask is placed where the party is drawn while the camera glides; a tagged light under a blended sprite counts only with at least a quarter share.

### F. `v0.5.4` Effects Pass
Details, measurements and what was not seen: Section 7B.

26. **Independent waves:** each light takes its own brightness from `flame`, `pulse` or `hum` (`wave=`), and its texels bloom with it.
27. **World effects by tag:** save points, gates, teleporters, Telepods, beam pads and arcs.
28. **Reactive light (`lm_react()`, `react_grid()`, `react_pool()`):** `video.c` marks effect pixels in the layer mask; a 63x31 grid turns them into cast light and haze, apart from the 64-light cap.
29. **Ripples and shimmer (`ripple_mask()`, `hd2d_composite.frag`):** the strength travels in the layer mask's alpha byte. No extra pass.
30. **Fog and text boxes:** 2300 AD fog stays in its room at 60 fps; torches below a text box keep their light when zoomed out.
31. **Telemetry:** `lights:` and `perf:` lines in `eggoftime.log`.
32. **Clean kits:** compilers map source folders to `/build/...`; `kit-paths.py` scrubs the staged RADV archive and refuses a kit with a local path or user name.

---

## 4. Complete File & Patch Inventory (`PS5_EggOfTime` & `egg-of-time`)

### A. `PS5_EggOfTime` Repository Layout (`78` Tracked Files at `v0.5.4`)

| Group | Files | Contents |
| :--- | ---: | :--- |
| Root | 5 | `.gitignore`, `README.md`, `CHANGELOG.md`, `LICENSE`, `LICENSING.md` |
| `docs/` | 14 | `LIGHTS.md`, `MASTER_REFERENCE.md` *(both new in `v0.5.3`)*, `screenshots/` (12 WebP, a 6×2 comparison grid) |
| `licenses/` | 12 | `EggOfTime-LICENSE.md`, `FFmpeg-LGPL-2.1.txt`, `GPL-3.0.txt`, `LICENSING.md`, `LLVM-Apache-2.0.txt`, `MIT.txt`, `MinGW-w64-winpthreads.txt`, `PS5_Vulkan-LICENSE.txt`, `Python-PSF-2.0.txt`, `Zlib.txt`, `fusion-pixel-font.txt`, `xBRZ-License.txt` |
| `ps5/` | 1 | `lights.txt` *(new in `v0.5.3`)* |
| `ps5/cmake/` | 1 | `ps5-game.cmake` |
| `ps5/patches/` | 2 | `egg-of-time.patch`, `sdl.patch` |
| `ps5/sce_sys/` | 4 | `param.json`, `icon0.png`, `pic0.dds`, `pic1.dds` |
| `ps5/sdl/` | 3 | `SDL_ps5audio.c`, `SDL_ps5joystick.c`, `SDL_ps5video.c` |
| `ps5/shaders/` | 5 | `hd2d_atlas.glsl` *(new in `v0.5.3`)*, `hd2d_composite.frag`, `hd2d_extract.frag`, `hd2d_kawase.frag`, `hd2d_vert.vert` |
| `ps5/src/` | 11 | `crashlog.c`, `platform.{c,h}`, `ps5_hd2d.{c,h}`, `ps5_hd2d_spv.h`, `ps5_lightmap.{c,h}` *(new in `v0.5.3`)*, `ps5_vk_interop.h`, `shims.c`, `startup.c` |
| `ps5/stubs/` | 1 | `libSceMouse_stub.c` |
| `ps5/tools/` | 20 | listed below |

- **`ps5/lights.txt`** — `82,111 B`, `1,481` lines: `1,246` `tile` lines (tags) on `1,009` different tiles, `63` `light` lines, `86` comments, `86` blank. The game reports `1009 tiles, 1246 tags, 69 kinds`: 6 built-in + 63. `66` kinds are used by tags. `668` tags are held to rooms by `loc=`.
- **CMake & patches:**
  - `ps5/cmake/ps5-game.cmake` — Sets `-march=znver2 -g1 -ffunction-sections -fdata-sections -fno-omit-frame-pointer`, `EGG_PS5=1`, `_setjmp=setjmp`, `_longjmp=longjmp`, `EGG_MEDIA=ON`, `EGG_SINGLE_SCREEN=ON`, `EGG_RETROACHIEVEMENTS=OFF`, `EGG_RUNTIME_ONLY=OFF`, builds `libps5_platform.a` (since `v0.5.3` with `ps5_lightmap.c`), forces static patched SDL3, links `libxbrz.a` + 5 FFmpeg `.a` libs, overrides link command to `ps5/tools/link-title.sh`.
  - `ps5/patches/egg-of-time.patch` — `159,790 B`, `30` files, `+1,673 / -121`, against `egg-of-time` `fa13b7b`; byte for byte the working tree's `git diff`.
  - `ps5/patches/sdl.patch` — `11,882 B`, `10` files, `+167 / -0`, against SDL `release-3.4.10`; unchanged since `v0.5.2`.
- **PS5 runtime platform (`ps5/src/`, `ps5/sdl/`, `ps5/stubs/`):**
  - `ps5/src/startup.c` — `__attribute__((constructor)) ps5_startup()`: calls `platform_init(PS5_TITLE_NAME)`, creates `/data/eggoftime/{,rom,saves,mods,steam}` and *(v0.5.3)* `mods/lights` (`0777`), installs `ps5_crashlog_install()`, loads `/app0/env.txt` then `/data/eggoftime/env.txt`.
  - `ps5/src/crashlog.c` — Async-signal-safe `sigaction` (`SA_SIGINFO | SA_RESETHAND`) for `SIGSEGV`, `SIGBUS`, `SIGILL`, `SIGFPE`, `SIGABRT` + `ps5_crashlog_write_fatal()` for `rt_fatal()`. Writes `/data/eggoftime/crash.log` + `stderr`/`klog` with `__ehdr_start` PIE base, `rip` offset, `rbp` 24-frame backtrace, 48-slot (`RING_SLOTS=48`, `RING_LEN=160`) lock-free `ps5_crash_note()` ring buffer, and locked `in_crash = 1`.
  - `ps5/src/shims.c` — Implements `ps5dl_*` bindings (`isatty`, `getresuid`, `getresgid`, `dl_iterate_phdr`, `fchown`, `fork`, `vfork`, `setsid`, `pathconf`, `getnameinfo`, `gai_strerror`, `lstat`, `tmpfile` → `/data/eggoftime/.tmp-%d`, TSC-anchored `clock_gettime`, atomic `mkstemp`, and `/proc/self/exe` → `/app0/eboot.bin` `readlink`).
  - `ps5/src/platform.{c,h}` — `klog` capture, splash hide, `catchReturnFromMain()` (`sceSystemServiceLoadExec("exit", NULL)`), 4-player `libScePad`, `libSceMouse`, `libSceKeyboard`, `libSceAudioOut`.
  - `ps5/src/ps5_hd2d.{c,h}`, `ps5_hd2d_spv.h`, `ps5_vk_interop.h` *(v0.5.2, extended in v0.5.3)* — The 6-pass post-processor, its precompiled SPIR-V, and the SDL interop. `v0.5.3` adds `ambient`, `light_strength` and `show_lights` to its settings.
  - `ps5/src/ps5_lightmap.{c,h}` *(v0.5.3, extended in v0.5.4; `48,494 B` + `4,574 B`)* — The light map: parser, tile lookup, captures, `grow()`, `track()`, `light_pool()`, atlas. Plain C without Vulkan or game headers.
  - `ps5/sdl/{SDL_ps5video.c,SDL_ps5audio.c,SDL_ps5joystick.c}` & `ps5/stubs/libSceMouse_stub.c`.
- **PS5 dashboard metadata (`ps5/sce_sys/`):** `param.json` (`PPSA99395`, `1 GiB` `flexibleMemorySize`), `icon0.png` (`512×512`), `pic0.dds` & `pic1.dds` (`3840×2160` BC7).
- **Build, packaging & clean-room host tools (`ps5/tools/` — 20 files):**
  - `build.sh`, `cc-init-array.sh`, `link-title.sh`, `setup-sdl.sh`, `setup-ffmpeg.sh`, `setup-xbrz.sh`, `setup-sdk.sh`, `png-to-title-dds.py`, `edit-source.py`, `run.sh`.
  - `deploy.sh` — Uploads what changed over FTP, and `eboot.bin` and *(v0.5.3)* `lights.txt` always.
  - `build-shaders.sh` *(v0.5.3)* — Rebuilds `ps5_hd2d_spv.h` from `ps5/shaders/` (development only).
  - `light_tagger.html` *(v0.5.3)* — Offline page for tagging room captures; also in both kits.
  - `package-builder-kit.sh` — Packages lean Linux/WSL2 clean-room kit (`PS5_EggOfTime-BuilderKit-Linux-v<version>.zip`; pass `X.Y.Z` without leading `v`).
  - `build-win.py` — Pure-Python zero-WSL2 Windows build orchestrator bundled as `build.py` in the Windows Builder Kit.
  - `kit-paths.py` — `scrub` blanks the build paths in the staged RADV archive, `check` refuses a staged kit that names this PC's folders or user (since `v0.5.4`; run by both packagers).
  - `package-windows-kit.sh` — Packages zero-install portable Windows x64 clean-room kit (`PS5_EggOfTime-BuilderKit-Windows-v<version>.zip`, including `MinGW-w64-winpthreads` `SOURCE.txt` provenance; pass `X.Y.Z` without leading `v`).
  - `pack_hd.py` *(added `v0.5.0`, fixed `v0.5.1`)* — Clean-room CLI packer converting `sheets/`/`frames/`/`screens/` 4× PNG trees in `sheets/ → screens/ → frames/` precedence with unpaletted sprite fallback into 4 KiB-aligned `EGGHD01` `hd_pack.bin` + SHA-256 stamping.
  - `convert_hd_livepal.c` *(added `v0.5.0`, `327` lines)* — Clean-room 8-thread C converter turning static-RGBA v1 packs into Dual-Index Live-Palette v2 (`indexed = 2`) packs.
- **Builder Kit contents (`v0.5.3` and `v0.5.4`):** Windows `3,461` ZIP entries, Linux `3,299`.

### B. All `30` Patched Upstream Files in `ps5/patches/egg-of-time.patch` (`fa13b7b` + `+1,673 / -121`, `159,790 B`)

| File | Lines (`+` / `-`) | Exact Changes & Reason |
| :--- | :--- | :--- |
| `CMakeLists.txt` | `19 / 8` | Wraps `find_package(Python3)` with `CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER` for host codegen; under `if(PS5)` builds `eggoftime_game` as `OBJECT` (`-O1 -w -fwrapv`) linked directly into `eggoftime`. |
| `runtime/rt_dispatch.c` | `6 / 1` | Under `#ifdef EGG_PS5`, binds `extern const RtGame egg_game;` directly and sets `#define UNLOAD(lib) ((void)0)` (no `dlopen`). |
| `runtime/main.c` | `30 / 2` | Pins `install_dir="/app0/"`, `data_dir="/data/eggoftime/"`, calls `make_mod_folders()`; hooks `ps5_crash_note(line)` in `log_output()`; captures `open_err` before SDL log calls and keeps `log_output` active (forwarding to `klog`) even if `eggoftime.log` cannot open; calls `ps5_crashlog_write_fatal(msg)` in `rt_fatal()` before `exit(1)`. |
| `runtime/game_build.c` | `6 / 0` | Adds `kit_path(rom, sizeof rom, DEFAULT_ROM)` fallback so `/app0/rom/CT.nds` loads read-only when absent from `/data/eggoftime/rom/`. |
| `runtime/boot.c` | `10 / 0` | Redirects `rt_rom.save_path` (`%ssaves/%.*s.sav`) and `rt_rom.state_path` (`%ssaves/%.*s.state`) into `rt_data_dir()` (`/data/eggoftime/saves/`). |
| `runtime/resume.c` | `8 / 3` | Derives `.resume` and `.resume.sav-id` from `rt_rom.save_path` instead of `rt_rom.path` so auto-resume writes to `/data/eggoftime/saves/`. |
| `runtime/movie.c` | `4 / 0` | Pins `c->thread_count = 6` under `#ifdef EGG_PS5` for deterministic Zen 2 FFmpeg decode within 1 GiB RAM. |
| `runtime/display.h`, `runtime/display.c` | `8 / 1`, `573 / 23` | Adds `FILTER_XBRZ` (`xBRZ 4x`) + **(v0.5.1)** `FILTER_AUTO` (`active_filter()` couples `Sharp` with `hd_pack.bin`, `xBRZ 4x` without), curated PS5 4K defaults (`11x`, `77%`, `16:9`, `Smaller`, `60 fps`, `Off` frameskip) with `cfgver = 2` migration, `OLED` color LUT (`SET_COLOR = 4`), tightened PS5 `display_setting_shown()`, and Dual-Layer HD Alpha-Blending (`sample_hd_texel()`, `hd_mix2()`); retains `v0.5.0` Dual-Index Live-Palette (`indexed = 2`) SWAR blending, trophy popups, direct `/data/eggoftime/steam` scan, and flushed setting logs. **(v0.5.2)** HD-2D settings (`hdlighting`, `hdbloom`, `hdrelief`, `hdtilt`, `hdera`), the custom-pass call, UI drawn after it, and the opaque-tile pinhole seal. **(v0.5.3)** `Light tools` (`lighttools`), `lm_poll()`, and the atlas built each time the picture is shown (`lm_build_atlas()`), so that the party's mask follows the camera's glide. **(v0.5.4)** The `perf:` line. |
| `runtime/gfx_mod.h`, `runtime/gfx_mod.c` | `2 / 1`, `302 / 10` | Adds `EGGHD01` binary `hd_pack.bin` loader (`/data/eggoftime/mods/graphics/hd_pack.bin`) with lock-free atomic fast path + thread-safe **128 MiB Clock-LRU cache** (`PACK_CACHE_SLOTS = 32768`, 4 KiB page-aligned `pread()`), skipping loose PNG scans when active while preserving `fonts/` and `steam/`; **(v0.5.1)** exports `gfxmod_pack_active()` for `FILTER_AUTO` and adds opt-in `EGG_LOG_MISSES=1` deduplicated VRAM tile-miss logging to `/data/eggoftime/tile_misses.bin`. **(v0.5.2)** `GfxHdTile.opaque`, set by `tile_is_opaque()` when the pack loads. |
| `runtime/video.h`, `runtime/video.c` | `14 / 1`, `277 / 36` | Extends `VideoHd` with `tile2`, `pal2`, `weight2` and updates `mix_strip()`, `render_engine_line_ref()`, master brightness scaling, and `hd_differs()` for Dual-Layer HD Alpha-Blending across translucent overlays (fog, snow, pillars, water) and lower-layer HD promotion. **(v0.5.2)** Per-pixel HD-2D layer mask (R emissive, G relief, B UI). **(v0.5.3)** Hands each tile to the light map (`lm_tile()`, `lm_light_at()`) with or without an HD pack, puts the light in the mask's alpha, keeps the party's mask apart, no longer takes fog and shadows for light, and feeds room captures. **(v0.5.4)** Marks effect pixels for the reactive light, keeps tile sources under a text box (`under_hd`), and keeps the 2300 AD fog inside its room at 60 fps. |
| `runtime/single_screen.h`, `runtime/single_screen.c` | `5 / 0`, `16 / 1` | Exposes atomic `ss_in_map_view()` (`sc.kind == SCENE_MAP_VIEW`) so world map view uses 4× upscaling cleanly. |
| `runtime/local_achievements.h`, `runtime/local_achievements.c` | `4 / 0`, `161 / 6` | Bumps `LA_COUNT` to `32`; adds `platinum_master` (*Master of Time*, 100 pts, procedural `29×29` `build_platinum_badge()`) at index 0; gates `la_frame()` on `!ss_play_started() \|\| ss_in_warp() \|\| movie_running()` with `memset(held, 0)`; adds unlock memory diagnostics (`bank`, `story`, `endings`), `time(NULL) <= 0` guard, and explicit `fflush()` check before `fclose()` + `SDL_RenamePath()` (no `fsync`). |
| `runtime/sound.h`, `runtime/spu.c` | `3 / 0`, `56 / 0` | Adds lock-free (`SDL_AtomicInt`) `spu_play_trophy_chime(int platinum)` + `ps5_mix_trophy_chime()` (guarded by `#if defined(EGG_PS5) && !defined(SPU_CAPTURE)`) mixing 2-note bell (`0.70s`) and 5-note Platinum arpeggio (`1.15s`) directly into `spu_render()` before master gain/clamp. |
| `runtime/system_menu.c` | `73 / 1` | Strips 4 dead RetroAchievements rows (`ch_rows()` returns `[CH_LOCAL, CH_RESET]`), lands `ch_cursor = 2` on first trophy, shows `X / 32` on `ROW_CHEEVOS`, renders tier names (Platinum/Gold/Silver/Bronze), and updates Steam/trophy strings & footers for PS5. **(v0.5.2 / v0.5.3)** Shows the HD-2D and `Light tools` rows under **Picture**. |
| `runtime/touch_menu.c` | `18 / 0` | Draws 2px tier-colored left stripes and colored tier labels (`0xFFFFE880u` Platinum, `0xFF3FD2FFu` Gold, `0xFFE0D4C8u` Silver, `0xFF488AD8u` Bronze) in `SM_ROW_ACHIEVEMENT`. |
| `runtime/ui_buttons.h`, `runtime/ui_buttons.c`, `runtime/ui_font.c`, `tools/battle_ui_test.c` | `3 / 3`, `9 / 13`, `8 / 8`, `1 / 1` | Eliminated cross-thread `SIGSEGV` (`NULL` dereference in `draw_icon()` at `ui_font.c:246`) in **System Settings → Controls** by replacing `ui_button_token()`'s shared `static UiButtonFace` buffer with a caller-owned stack `UiButtonFace *out` parameter and adding `family` / `f->symbol` bounds guards. |
| `runtime/button_art.c`, `runtime/gfx_font.c` | `1 / 1`, `1 / 1` | *(v0.5.2)* Fill the new `opaque` field of `GfxHdTile` with 0 for button art and font glyphs. |
| `runtime/discord_presence.h`, `runtime/discord_presence.c`, `runtime/sched.c` | `4 / 0`, `48 / 0`, `3 / 0` | *(v0.5.2)* Read Overlay 12's location-to-era table from the ROM once a frame (`dp_ps5_update_era()`, called from `sched.c`), and map End of Time and Spekkio's room to `0x2C`. *(v0.5.3)* Also report the room to the light map (`lm_set_location()`). *(v0.5.4)* And whether a fight is on. |

### C. All `10` Patched SDL3 Files in `ps5/patches/sdl.patch` (`release-3.4.10` + `+167 / -0`, `11,882 B`)

| File | Lines (`+` / `-`) | Exact Changes & Reason |
| :--- | :--- | :--- |
| `CMakeLists.txt` | `31 / 0` | Under `if(PS5)`: requires `SDL_PS5_PORT_DIR` / `SDL_PS5_PLATFORM_DIR`, adds the PS5 audio, joystick and video drivers, and enables Vulkan and SDL's Vulkan 2D renderer. |
| `include/build_config/SDL_build_config.h.cmake` | `3 / 0` | `SDL_AUDIO_DRIVER_PS5`, `SDL_JOYSTICK_PS5`, `SDL_VIDEO_DRIVER_PS5`. |
| `src/audio/SDL_audio.c` | `3 / 0` | Registers `PS5AUDIO_bootstrap`. |
| `src/audio/SDL_sysaudio.h` | `1 / 0` | Declares it. |
| `src/filesystem/unix/SDL_sysfilesystem.c` | `5 / 0` | `SDL_SYS_GetBasePath()` returns `/app0/` under `__PROSPERO__`. |
| `src/joystick/SDL_joystick.c` | `3 / 0` | Registers `SDL_PS5_JoystickDriver`. |
| `src/joystick/SDL_sysjoystick.h` | `1 / 0` | Declares it. |
| `src/render/vulkan/SDL_render_vulkan.c` | `116 / 0` | `SDL_PS5_VulkanBeginCustomPass()` / `SDL_PS5_VulkanEndCustomPass()` for the HD-2D passes *(v0.5.2)*. |
| `src/video/SDL_sysvideo.h` | `1 / 0` | Declares `PS5_bootstrap`. |
| `src/video/SDL_video.c` | `3 / 0` | Registers it. |

---

## 5. Complete Obstacle & Root-Cause Fix Ledger (`Bring-Up` → `v0.5.4`)

| # | Release | Symptom / Failure | Root Cause | Exact Fix Applied |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Bring-Up | `prospero-lld: /usr/lib/llvm-18/bin/ld.lld: No such file` | Host lacked `lld-18` | `sudo apt install -y lld-18 lld`, cleaned `.deps/work/radv-build-ps5-release`, rebuilt RADV |
| 2 | Bring-Up | `build/host/ps5-native-tool: No such file` | `make libc` outputs to `build/runtime-shim/` | Copied to `PS5_Vulkan/build/host/ps5-native-tool` |
| 3 | Bring-Up | Terminal heredocs truncated mid-file | WSL2/Windows Terminal paste buffer drops over ~1.5 KB | Added `cliprun()` in `~/.bashrc` |
| 4 | Bring-Up | `rt_dispatch.c: undeclared identifier lib` | `UNLOAD(lib)` referenced unused var on PS5 | `#define UNLOAD(lib) ((void)0)` |
| 5 | Bring-Up | `ld.lld: unknown argument -Wl,-rpath,$ORIGIN` | CMake appended Linux RPATH | Stripped `-Wl,-rpath,*` in `link-title.sh` |
| 6 | Bring-Up | `null_imports: mkstemp readlink` | RADV imports live only in unloaded PS5 modules | Implemented `ps5dl_mkstemp` & `ps5dl_readlink` in `shims.c`, bound in `link-title.sh` |
| 7 | Bring-Up | `ps5-native-tool` rejected ~6,700 `WEAK UND` Mesa symbols | LLVM 18 `ld.lld` keeps weak undefs in `.dynsym` | Two-pass `weak-zero.rsp` + `weak-local.map` link in `link-title.sh` |
| 8 | `v0.1.0` | Saves/logs/resume attempted to write `/app0/` | Read-only `/app0/` mount | Split RO `/app0/` vs RW `/data/eggoftime/` across `main.c`, `boot.c`, `resume.c`, `game_build.c`, `startup.c` |
| 9 | `v0.2.0` | Single-screen world map blurry | Rendered at 1× native | Added `ss_in_map_view()` + 4× `scale2x` (upgraded to 4× `xBRZ` in `v0.3.0`) |
| 10 | `v0.2.0` | `build.cmd` failed with `cd: $1` / quote splitting | `cmd.exe` does not treat `'` as quotes and splits on `&&` | Switched to `WSLENV=KIT_DIR_WIN/p:ROM_WIN/p` + `set -efu; IFS=; cd -- ${KIT_DIR_WIN:?}; exec bash build.sh ${ROM_WIN:?}` |
| 11 | `v0.2.0` | `John Trnblom` mojibake / `UnicodeDecodeError` | CP-1252 `0x94` from clipboard pipe | Always write non-ASCII chars via Python `\uXXXX` escapes + UTF-8 check |
| 12 | `v0.2.0` | PS5Upload refused delete on `/data/homebrew/PPSA99395` | Active ShadowMountPlus mount lock | Upgrade via ShadowMountPlus *Uninstall* → *Delete source*, then upload |
| 13 | `v0.3.0` | *Connect Steam version* crashed instantly on PS5 | `SDL_ShowOpenFolderDialog()` unsupported on console SDL3 | Auto-detect & scan `/data/eggoftime/steam/` directly under `#ifdef EGG_PS5` |
| 14 | `v0.3.0` | Stale `media_stubs.c.o` remained in build dir | Switching `EGG_MEDIA` OFF → ON left old object | `rm -f media_stubs.c.o` + required object check in `package-builder-kit.sh` |
| 15 | `v0.3.0` | xBRZ colors swapped & alpha zeroed | `xbrz_tools.h` assumes `0xAARRGGBB` + `0x00` RGB alpha vs SDL `ABGR8888` | Swapped R/B helpers and forced `0xFF000000u` alpha in `setup-xbrz.sh` |
| 16 | `v0.4.0` | `sound_dump.c` duplicate symbols | `sound_dump.c` `#include`s `spu.c` with `SPU_CAPTURE` | Guarded chime code with `#if defined(EGG_PS5) && !defined(SPU_CAPTURE)` |
| 17 | `v0.4.0` | `*.o.d` clean-room glob found nothing | Ninja stores deps in `.ninja_deps` | Switched audit to `ninja -C build/game -t deps` (`71` `runtime/*.o`, 0 `gen/` deps) |
| 18 | `v0.4.0` | `1.30 GiB` PS5Upload transfer / `.ava-part` lock | Outer Builder Kit folder uploaded instead of `dist/PPSA99395` | Cleared `.ava-part`, documented uploading only `dist/PPSA99395/` (`~211 MiB`) |
| 19 | `v0.4.1` | Saves/resume appeared wiped & `eggoftime.log` frozen | ShadowMountPlus `[FAKELIB]` `/data` mount inactive after reboot | Reboot + re-run ShadowMountPlus; verified `/data -> /mnt/sandbox/PPSA99395_000/data` |
| 20 | `v0.4.1` | 5 false trophies unlocked at Lucca's Telepod → 600 AD | `la_frame()` polled memory during warps/cutscenes | Gated `la_frame()` on `!ss_play_started() \|\| ss_in_warp() \|\| movie_running()` + `memset(held, 0)` |
| 21 | `v0.4.1` | `rt_fatal()` exited with no `crash.log` & truncated dumps | `exit(1)` bypassed signal handler; `RING_SLOTS=8` too small | Added `ps5_crashlog_write_fatal()` (locked `in_crash=1`), `RING_SLOTS=48`, `open_err` + `klog` fallback |
| 22 | `v0.4.1` | `fsync` unsafe for `local_achievements.ini` | `libc.prx` does not export `fsync` | Verified via `nm -D`; used explicit `fflush(f)` check before `fclose()` + `SDL_RenamePath()` |
| 23 | `v0.4.1` | PS5Upload Remote Play froze mid-gameplay | HEVC decode error on the PC in PS5Upload `v14.0.3` | Switched Remote Play to H.264 1080p 60fps |
| 24 | `v0.4.2` | Builder Kit failed in folders with spaces at `[3/4]` & `[4/4]` | `xargs` split on whitespace; `prospero-lld:61` had unquoted `$PIE $LDSCRIPT` | `find -print0 \| sort -z \| xargs -0` + patched staged `prospero-lld` to `${PIE:+"$PIE"} ${LDSCRIPT:+"$LDSCRIPT"}` |
| 25 | `v0.4.2` | Bare WSL2 missing `llvm` passed preflight; `tmpfile()` targeted RO `/app0/userdata/` | `build.sh` did not check `LLVM_BINDIR`; `shims.c` had DevilutionX path | Added `prospero-llvm-config --bindir` check for `ld.lld`/`llvm-nm`; moved `ps5dl_tmpfile()` to `/data/eggoftime/.tmp-%d`; deleted `setup-source.sh`/`vm.sh` |
| 26 | `v0.4.3` | MinGW `zlib` cross-build skipped compiling Windows objects | `cp -a` copied already-built Linux `zlib-1.3.2` dir, so `make` saw ELF `libz.a` as up-to-date | Extracted cleanly from `PS5_Vulkan/.deps/native/zlib/zlib-1.3.2.tar.gz` before running `win32/Makefile.gcc` |
| 27 | `v0.4.3` | `ps5-native-tool.exe` & `cmd.exe` failed on `\\wsl.localhost\...` UNC path & escaped quotes | Windows tools collapsed `\\wsl.localhost\...` and WSL interop escaped inner quotes in `cmd.exe /c` | Tested on real `C:\...` path, `cd`ed into Windows folder first, passed `WSLENV="EGG_NO_PAUSE${WSLENV:+:$WSLENV}"`, ran `(cd ... && cmd.exe /d /c build.cmd)` |
| 28 | `v0.4.3` | Subsequent `cliprun` commands skipped after launching a Windows `.exe` | WSL2 interop let `.exe` drain the rest of `cliprun`'s piped stdin | Appended `</dev/null` to every Windows `.exe` invocation inside `cliprun` |
| 29 | `v0.4.3` | `dsd.exe` imported `VCRUNTIME140.dll` | Fresh Windows PCs without VC++ Redistributable would fail to launch `dsd.exe` | Copied `vcruntime140.dll` (and `vcruntime140_1.dll` if present) from embeddable Python beside `tools/dsd/dsd.exe` |
| 30 | `v0.4.3` | `git push origin main v0.4.3` rejected `main` after tagging | Remote `origin/main` had non-overlapping `README.md` screenshot commit `d3a8e74` | Verified diff (`git diff HEAD~1..origin/main`), rebased (`git rebase origin/main` → `8898754`), force-updated tag `v0.4.3`, then published release |
| 31 | `v0.4.4` | `SIGSEGV` (`si_addr=0x0`) in `draw_icon()` (`ui_font.c:246`) while viewing Controls menu | Cross-thread data race on `static UiButtonFace face` in `ui_buttons.c` between main menu thread and DS screen thread | Changed `ui_button_token()` to populate caller-owned stack `UiButtonFace *out` and added `family`/`f->symbol` bounds guards |
| 32 | *(v0.4.5)* | 2× speed button ran far too fast in `dev/v0.4.5-gpu` | SDL 3.4.20 `SDL_GPU` / 6-thread xBRZ pacing behavior | Abandoned `v0.4.5`, restored `v0.4.4` 4-thread xBRZ baseline on `main`, and deleted/GC-pruned `dev/v0.4.5-gpu` (`748a401`) |
| 33 | `v0.5.0` | Full-game 4× loose PNG pack exceeded PS5's `1 GiB` RAM cap (`748+ MiB` tiles) & took minutes to boot | `gfx_mod.c` decoded every PNG into heap RAM on startup | Built `EGGHD01` binary `hd_pack.bin` streamer + lock-free 128 MiB Clock-LRU NVMe cache (`~133 MiB` RAM, `2 ms` boot) |
| 34 | `v0.5.0` | Wrong colors in shared rooms (End of Time `Bg_0169`, `Bg_0007` void mist, fades, animated tiles) | Static-RGBA v1 HD tiles baked one default palette per tile | Added Dual-Index Live-Palette (`indexed = 2`) 17-step SWAR blending in `runtime/display.c` + `convert_hd_livepal.c` |
| 35 | `v0.5.0` | TrueType UI text looked tiny and faded gray; old `segoeui.ttf` silently won if left in folder | `gfx_font.c` divides `height - 2` by `ascent - descent` (thin `segoeui.ttf` shrank to `3.15–4.2 px` caps); `gfx_mod.c` loads `.ttf` alphabetically, last wins | Switched to bold `arialbd.ttf` + `font.ini` (`9.5` big / `7.5` small), removed old `segoeui.ttf`, left System Settings font size on default |
| 36 | `v0.5.0` | `README.md` `cliprun` patch failed on `4×` / `4[×x]`, and packagers wrote `*-vv0.5.0.zip` | PowerShell clipboard pipe mangled raw Unicode `×`; packager scripts already prepend `v` to `$1` | Kept scripts 100% 7-bit ASCII (using `\uXXXX` inside Python) and passed `0.5.0` without leading `v` |
| 37 | `v0.5.0` | `git for-each-ref 'refs/heads/*0.4.5*'` missed `dev/v0.4.5-gpu` during cleanup | Git ref glob `*` does not match across `/` path separators | Explicitly targeted `refs/heads/dev/v0.4.5-gpu` with `git branch -D` + `reflog expire` + `gc --prune=now` |
| 38 | `v0.5.1` | 2300 AD domes (Proto/Arris/Trann/Keeper's), Death Peak & End of Time pillars rendered 100% stock pixels despite 99.9% `Map/Bg` pack coverage | `video.c` `VideoHd` held only 1 HD tile (`layer[0]` fog/beam) and collapsed `layer[1]` room pixels into a single 1× BGR555 `added` color during `effect == 1` alpha-blending | Added Dual-Layer HD Alpha-Blending (`tile2`, `pal2`, `weight2` in `video.h`/`video.c` + `hd_mix2()` in `display.c`) so both overlay and underlying room blend at 4× HD |
| 39 | `v0.5.1` | `FILTER_PIXEL` caused integer letterboxing (`2000p`) and nearest-neighbor shimmer at `11x` + `77%` zoom out | `display.c:698` & `1384` couple `FILTER_PIXEL` to `integer = 1` and `SDL_SCALEMODE_NEAREST` | Added `FILTER_AUTO` resolving to `FILTER_SHARP` when `hd_pack.bin` is active (zero double-filtering, full 4K 16:9 linear scaling) and `FILTER_XBRZ` when absent |
| 40 | `v0.5.1` | `eggoftime.ini` config version key would be ignored if it contained digits or underscores | `display.c:514` parses keys with `sscanf(line, " %31[a-z] = %n", ...)` | Used letters-only key `cfgver = 2` for one-time curated default migration |
| 41 | `v0.5.1` | Raw 8×8 tile sheets clobbered composed sprites/screens in `pack_hd.py`; 476+ NPCs/props (`Chara_0339+`, `Map/obj`, `WorldBg_0020..0038`, `effect/`, `warp/`, `Common/`, `menu/bg/`) were missing or collapsed | `pack_hd.py` walked `frames -> screens -> sheets` alphabetically with last-writer-wins; `remaster_full_4x.py` skipped files where `palette_for() == None` or excluded folders | Reversed `pack_hd.py` to `sheets -> screens -> frames` + safe fallback palette; built `remaster_v6_full.py` with anti-collapse palette sanitization, 512×512 shelf-packed GPU atlases, and C PNG unfilter/cropper (`/tmp/libfastpng.so`) reaching 138,416 keys (99.96% core ROM, 100% live static misses) |
| 42 | `v0.5.2` | ~67% top-left clipped viewport, duplicate warp portal & ghosted party in End of Time | `SDL_PS5_VulkanEndCustomPass()` reset `currentVertexBuffer = 0` mid-frame inside an unsubmitted command buffer | Removed `currentVertexBuffer = 0` reset from `ps5/patches/sdl.patch` (`11,882 B`) |
| 43 | `v0.5.2` | Repeating moving portal dots peeking through solid black border in Medina House | AI-upscaled 4× opaque black border tiles had single transparent corner texels (`d == 0`), causing `compose_rows()` to draw `below` | Added `GfxHdTile.opaque` (`tile_is_opaque()` in `gfx_mod.c`) so `!d` on opaque tiles falls back to `nat_px` instead of `below` |
| 44 | `v0.5.2` | Crono, yellow pie, plants, and appliances self-glowed on Rich | Opaque sprites and opaque BGs had non-zero emissive weights with luma/saturation boost | Set all opaque sprites (`layer[0] == 4`) to `mr = 0`, restricted opaque BG bloom to all-channel `min_rgb` pure-white peaks (`smoothstep(0.90, 0.97)`), and used nearest mask sampling in extract |
| 45 | `v0.5.2` | End of Time (`0x5c`) and Spekkio's room (`0x5d`) logged `era=0xff` | Overlay 12 table marks locs `0x1D0..0x1D3` with `era = 0xFF` | Mapped `area == 0x5c \|\| area == 0x5d` to `0x2C` in `dp_ps5_update_era()` |
| 46 | `v0.5.3` | Glowing pipes in the Black Omen's shafts (0x135) bloomed onto the black void (12.3% of dark texels visibly brighter), although the kind had `solid=1` | The black guard is a share of the *cast* light (atlas alpha). With `pool=0` nothing is cast, the share is 0 and bloom is unguarded | Give such kinds a small `pool` and a `radius` wider than the bloom. `omenpipe` ships `glow=0.2 pool=0.2 radius=64` (0.16%). Exceptions on purpose: `thruster`, `festoon` |
| 47 | `v0.5.3` | A kind and every tile line using it went dark | `number()` in `ps5_lightmap.c` rejects a `radius` below 4 (or above 300), the `light` line is left out, and the tiles then name an unknown kind | Stay in range even for a kind that gives no light (`unlit`: `radius=4`). Check the game's log for `(some lines left out)` |
| 48 | `v0.5.3` | Candelabra dark in **all** their rooms once Ozzie's Fort made the list twelve rooms long | `LmTag.locs[8]`: a `tile` line with more than 8 rooms in `loc=` is left out whole; the PC overlays do not know the limit | `tag.py` splits long lists into several lines for the same tile |
| 49 | `v0.5.3` | Leene Square by night (0x051): the bottom of the picture bloomed more than the top | `LIGHTS_MAX = 64` cast lights, found from the top down; hundreds of bulbs show, and `solid=1` guards bloom only where light is cast | `festoon` uses `pool=0.02 solid=0` and lets `glow`, which has no limit, do the work |
| 50 | `v0.5.3` | Tagging the lime torches of 0x288 by colour also caught the mist drifting over them, and so the whole room | The mist's tiles pass a colour test too | `RECOLOR` in `tag.py`: a known light in other colours takes only tiles that have the old kind, with exactly its texels |
| 51 | `v0.5.3` | 5 texels on Crono were tagged in nearly every room of the game | A tag box around a pipe caught two of Crono's own tiles, and a tag holds wherever its tile is drawn | `SKIP` in `tag.py` (those two, and three log tiles shared with cooking fires); `where.py` after tagging finds such a mistake |
| 52 | `v0.5.3` | `elc.py` used 26 GB of RAM | It loads every capture at once (1,249 then, 1,542 now) | Use `crop.py`, `chk.py` and `last.py` instead; never run `elc.py` as a command |
| 53 | `v0.5.3` | A changed `lights.txt` could stay old on the console | The uploader skips files whose size has not changed, and a tuned value often keeps the size | `deploy.sh` passes `--always lights.txt`; `build.sh` refreshes the copy in `dist/` on every run. By FTP, make sure the file is replaced |
| 54 | `v0.5.3` | The torches of the Northern Ruins and Giant's Claw were lit orange, though blue and green | A tile's hash does not cover its palette: the same picture in other colours is the same tile | Own kinds held to their rooms (`LOCS`), with their lines after the general ones, as the last matching line wins |
| 55 | `v0.5.3` | An End of Time portal lit the outline of a character standing before it | A tagged layer counted as light even under a nearly opaque blended sprite | `video.c`: the lower layer counts only with at least a quarter share (`weight2` 4 of 16) |
| 56 | `v0.5.3` | Strong light from the Volcano's lava would flood the rock beside it | `grow()` merges a lake into one light, which falls from its bounding box | Big lights stay weak (`lava`: `glow=0.04 pool=0.45 haze=0`) |
| 57 | Fixed in `v0.5.4` | Files in both `v0.5.3` kits contain build paths from the development PC's home folder, and so its Linux username: 82 files in each (71 `runtime/*.o`, 10 static libraries, 1 text file) | Compiled with absolute source paths | `-ffile-prefix-map` in `ps5-game.cmake`, `setup-ffmpeg.sh` and `setup-xbrz.sh`; FFmpeg's `config.h` cleaned before it compiles; the staged RADV archive's debug paths overwritten at the same length by `kit-paths.py scrub`; both packagers run `kit-paths.py check` and refuse a kit with any local path or user name |
| 58 | Fixed in `v0.5.4` | Torches just below a text box at the top of the screen went dark until it closed | On the box's lines the room is drawn again into `under[]`, without tile sources, so no tag matched | `video.c` keeps the sources (`under_hd`). Zoomed out only; at 100% zoom the room there still counts as interface |
| 59 | `v0.5.4` | At 60 fps the fog of the 2300 AD domes spilled onto the black sides beside the room | The repeated fog layer (BG0) was drawn past the room's ends | `video.c` takes BG0 out of `repeat_bgs` and `wide_bgs` while `ws_field_fog()` knows it as fog. Above 60 fps it can still show there when a fight starts |
| 60 | `v0.5.4` | The light map's messages were missing from `eggoftime.log` | `say()` wrote to klog only | They go through `rt_log()`, to both logs |

---

## 6. PS5 Deployment Paths, Runtime Settings & Private Local Assets

Local paths, backups and private assets of the development PC are left out of this copy on purpose. The paths on the console are in [README.md](../README.md#ps5-file-locations). For the light map:

- **Shipped:** `/data/homebrew/PPSA99395/lights.txt`, beside `eboot.bin` (`/app0/lights.txt` to the game).
- **Your own, read over it:** `/data/eggoftime/mods/lights/lights.txt`; with **Light tools** on, a change shows in about two seconds. How to use it: [LIGHTS.md](LIGHTS.md#a-quick-tuning-no-new-captures).

---

## 7. Full From-Scratch Workspace Recreation & Future Release Workflow (`v0.5.4+`)

### Recreate Entire Workspace From Scratch (Clean Machine)

```bash
# 1. Host prerequisites (Ubuntu 24.04 / WSL2)
sudo apt update && sudo apt install -y \
    clang lld lld-18 llvm g++-mingw-w64-x86-64 python3 ninja-build cmake nasm unzip git gh
# Install Meson 1.13.1 into ~/.local/bin and add to PATH

# 2. Build PS5_Vulkan + RADV + libc.prx + ps5-native-tool
mkdir -p ~/ps5-recomp && cd ~/ps5-recomp
git clone https://github.com/mihawk-99/PS5_Vulkan.git && cd PS5_Vulkan && git checkout 7f492b4
bash tools/setup-native-dependencies.sh
make libc
MESON="$HOME/.local/bin/meson" bash tools/build-radv.sh release
mkdir -p build/host && cp build/runtime-shim/ps5-native-tool build/host/ps5-native-tool

# 3. Clone PS5_EggOfTime & upstream egg-of-time, extract ROM, apply patch
cd ~/ps5-recomp
git clone https://github.com/saltentrepreneur8534/PS5_EggOfTime.git
git clone https://github.com/power-pudu/egg-of-time.git
cd egg-of-time && git checkout -b ps5-port fa13b7b36de32922f51ed89dcbaac2f67669fa91
git apply ../PS5_EggOfTime/ps5/patches/egg-of-time.patch
# Place verified CT.nds at ~/ps5-recomp/egg-of-time/rom/CT.nds, then:
./tools/dsd/dsd rom extract --rom rom/CT.nds --output-path extract

# 4. Build SDL3, FFmpeg 8.1.4, xBRZ 1.9, runtime & signed PPSA99395 eboot.bin
cd ~/ps5-recomp/PS5_EggOfTime
bash ps5/tools/build.sh

# 5. Stage .deps/win-tools/ (required only to package the Portable Windows Builder Kit)
#    - Cross-compile static zlib-1.3.2 (from PS5_Vulkan/.deps/native/zlib/zlib-1.3.2.tar.gz)
#      + PS5_Vulkan/tooling/native/{native_app_builder,self_container,elf_object,sce_module_writer}.cpp
#      with x86_64-w64-mingw32-g++ -std=c++20 -O2 -DNDEBUG -static -static-libgcc -static-libstdc++
#      into .deps/win-tools/ps5-native-tool.exe (stripped).
#    - Download dsd-windows-x86_64.exe (v0.12.1) -> .deps/win-tools/dsd.exe
#    - Extract python-3.13.13-embed-amd64.zip -> .deps/win-tools/python/
#    - Extract minimal bin/{clang-18.exe,ld.lld.exe,llvm-nm.exe,libLLVM-18.dll,libclang-cpp.dll,
#      libc++.dll,libwinpthread-1.dll,libunwind.dll}, lib/clang/18/include/, and LICENSE.TXT
#      from llvm-mingw-20240619-ucrt-x86_64.zip -> .deps/win-tools/llvm/
```

### Build or Update a Clean-Room `hd_pack.bin` (Optional User Workflow)

```bash
cd ~/ps5-recomp/PS5_EggOfTime
python3 ps5/tools/pack_hd.py --rom /path/to/CT.nds --src /path/to/graphics --out hd_pack_v1.bin
cc -O3 -pthread ps5/tools/convert_hd_livepal.c -o /tmp/convert_hd_livepal
/tmp/convert_hd_livepal hd_pack_v1.bin hd_pack.bin
python3 ps5/tools/pack_hd.py --stamp-sha256 hd_pack.bin
```

### Standard Repeatable Workflow for Future Releases (`v0.5.4+`)

```bash
cd ~/ps5-recomp/PS5_EggOfTime
git fetch origin && git status -sb

# 1. Re-export exact upstream patch & verify reverse-apply
git -C ~/ps5-recomp/egg-of-time diff > ps5/patches/egg-of-time.patch
git -C ~/ps5-recomp/egg-of-time apply --reverse --check "$PWD/ps5/patches/egg-of-time.patch"

# 2. Rebuild eboot.bin & verify 0 gen/ dependencies across all runtime/*.o objects
bash ps5/tools/build.sh
ninja -C build/game -t deps | awk '/^CMakeFiles\/eggoftime\.dir\/runtime\/.*\.o:/{rt=1;o=$1;next} /^[^ ]/{rt=0;next} rt && /\/gen\//{print o,$0}'

# 3. Package BOTH clean-room Builder Kits (pass X.Y.Z WITHOUT leading 'v')
VER="0.5.4"   # published: set the next version before a new release
bash ps5/tools/package-windows-kit.sh "$VER"
bash ps5/tools/package-builder-kit.sh "$VER"
# Clean-room verify:
#   - Linux: extract to /tmp, drop CT.nds, run bash ./build.sh </dev/null
#   - Windows: extract to %TEMP%\EggKit Test v${VER}\, drop CT.nds,
#              run printf "\r\n\r\n" | (cd "$WIN_DIR_WSL" && cmd.exe /d /c build.cmd)
#   - lights.txt (v0.5.3+), in BOTH clean-room results:
#       cmp ps5/lights.txt <kit>/dist/PPSA99395/lights.txt      (must be silent)
#       grep -c '^tile ' <kit>/dist/PPSA99395/lights.txt        (1011 at v0.5.3, 1141 from v0.5.4 step 3, 1246 since step 5)
#     and in the game's log (console: /data/eggoftime/eggoftime.log):
#       "793 tiles, 1011 tags, 59 kinds" at v0.5.3, "1009 tiles, 1246 tags, 69 kinds" since v0.5.4 step 5, never "(some lines left out)"
#   - Build paths: both packagers print "Path check passed"; to check an unpacked kit: python3 ps5/tools/kit-paths.py check <kit>
#   - Confirm exact eboot.bin byte-size parity + ps5-native-tool.exe self --inspect valid.
#   - Hardware test on PS5: ShadowMountPlus -> Uninstall -> Delete source -> PS5Upload dist/PPSA99395 -> Remount.

# 4. Update README.md, CHANGELOG.md (& LICENSING.md if deps changed) via pure-ASCII Python \uXXXX,
#    run clean-room staged audit, commit, tag, push & publish BOTH archives:
git add <exact-tracked-files>
git commit -m "Release v${VER}: <summary>"
git tag -a "v${VER}" -m "Release v${VER}: <Summary>"
git push origin main "v${VER}"
gh release create "v${VER}" \
  "dist/PS5_EggOfTime-BuilderKit-Windows-v${VER}.zip" \
  "dist/PS5_EggOfTime-BuilderKit-Linux-v${VER}.zip" \
  --repo saltentrepreneur8534/PS5_EggOfTime \
  --target main \
  --title "$(python3 -c "print('v${VER} \u2014 <Summary>')")" \
  --notes-file "/tmp/v${VER}-notes.md"
```

### Next Roadmap Milestones (after `v0.5.4`)
- **Done:** the full-game HD-2D light map, the effects pass, the live PS5 test, and build paths out of the kits.
1. **Measure on the console** (`perf:` line): Leene Square by night (0x051, 64 lights), lava rooms (0x266), and a run with `hd_pack.bin`.
2. **Still open:** the points under "What comes next" in Section 7A.
- **Later:** full graphics overhaul with **EggHD Studio** (`saltentrepreneur8534/EggHD_Studio` `v0.2.1`); optionally a clean-room all-in-one Windows builder GUI (`.exe`) without copyrighted assets.

---

## 7A. HD-2D Light Map: Complete Reference (`v0.5.3`)

The record of lighting the whole game: what was tagged where, and why. **To change or improve a light, start with [LIGHTS.md](LIGHTS.md), the full editing handbook:** [how the system works, with all limits](LIGHTS.md#1-how-the-system-works), [how to change lights](LIGHTS.md#2-how-to-change-lights),
[the checklist for every edit](LIGHTS.md#3-checklist-for-every-edit) and [the PS5 test](LIGHTS.md#4-after-the-ps5-test).

### Status at `v0.5.3` (2026-12-31)

**The static light map is complete: all `136` areas in the table under "Where it stands", every named area of the game** and the one playable "? ? ?" room. `1,011` tags, `793` tiles, `59` kinds.

| Part of the game | Areas |
| :--- | ---: |
| Present | 19 |
| Present and Middle Ages (Guardia Castle) | 1 |
| Middle Ages | 17 |
| Future | 13 |
| Prehistory | 10 |
| Antiquity | 15 |
| End of Time | 1 |
| Black Omen | 1 |
| Lost Sanctum (Prehistory and Middle Ages) | 15 |
| Dimensional Vortex | 35 |
| Time's Eclipse | 1 |
| Arena of the Ages | 1 |
| Scripted scenes | 6 |
| "? ? ?" | 1 |
| **Total** | **136** |

"Complete" means every light found was tagged, or the area was checked and has none to tag. **It does not mean every screen was seen.** Caveats:

- At its release `v0.5.3` had not run on a console; everything was judged on a PC, in Subtle with xBRZ 4x. **`v0.5.4` passed on a PS5** (Section 7B).
- Big rooms were checked at several positions, not every screen. Most boss fights and other points of the story were not seen, among them the Magus fight in 0x0AC. Of the Planar Interstice only one view was seen.
- Seen in pictures only, not captured: 0x28C, 0x27D, 0x0CC, 0x1AD, and the south part of 0x19F.
- The PC build crashes when started at the north end of Manolia Cathedral's hall (0x083) and at some spots of 0x273. Not looked into, nor tried on a console.
- Left dark in `v0.5.3`, lit by the `v0.5.4` effects pass: time gates, teleporters, Telepods, save points, bosses and magic.
- Unnamed and unused rooms were left alone. 0x1F1–0x1F6 are world maps, without tags: 0x1F1 Middle Ages (known from its exits only, not looked at), 0x1F2 Future, 0x1F3 Prehistory, and three for Antiquity: 0x1F4 the frozen ground, 0x1F5 the sky (Zeal), 0x1F6 the ground after the disaster. On 0x1F4 the Skyway's domes pulse between purple and red (effects pass).

### Live PS5 spot checks

The full checklist is in [LIGHTS.md, section 4](LIGHTS.md#4-after-the-ps5-test). In short:

- **Moving belts, 0x07E, 0x27D (rides on into 0x293) and 0x293:** do the lamps glow steadily? On the PC they hardly do, probably because dropped frames move them more than the 18 pixels `track()` allows. If they stay dim at 60 fps, look there, not in `lights.txt`.
- **Leene Square by night, 0x051:** the bulbs were toned down and approved in `v0.5.4`. No `perf:` figures were noted there yet, with all 64 lights in use.
- **Overall balance on the TV:** approved in `v0.5.4`. Good rooms to judge it: a dark room (0x0AC), a bright one, and a void (End of Time, 0x1D0). If everything is too strong or weak, try the presets first.
- **Text boxes:** torches just below a box at the top stay lit when zoomed out; at 100% zoom they go dark (Section 5, #58).

### Rules

- Never commit the ROM, extracted files, captures, pictures made from them, save files or generated code (`gen/`).
- Never tag by brightness alone. Characters, items, plants, food, appliances, clocks and eyes must not glow. Every tag comes
  from a box drawn by hand around one light, and is checked on the overlay.
- Tag and judge with xBRZ 4x, not the HD pack. Show before and after pictures of an area before going on to the next.
- `ps5/lights.txt` is the only light file. Do not keep test copies of it.

### What was done

- **Light map** (`ps5/src/ps5_lightmap.{h,c}`, `ps5/shaders/hd2d_*`, hooks in `ps5/patches/egg-of-time.patch`): tagged texels
  of native tiles light the floor, walls and characters. Tiles are known by the hash of their native bytes.
- **Stronger static glow:** light in the air (`haze`). Flames and lamps have a halo, sun windows slanted rays that start below
  the panes. It fades out at the room's walls and never shows in the flat dark outside a room.
- **Flames only:** a tight halo (`reach` 0.42) and a guard that keeps black black (`solid` 1). The dark behind the cage in
  Bekkler's tent stays at about 5-7 of 255, so the bars are sharp and the eyes stand out.
- **How it is stored:** the haze uses the unused right half of the half-size strip of the mask atlas: colour as a square root,
  and in alpha the share of the light that keeps off black. No extra texture or pass. The kinds' values are in the table at the
  top of `ps5_lightmap.c`.
- **Shipped file:** `ps5/lights.txt` is put beside `eboot.bin` by source builds and by both Builder Kits
  (`package-builder-kit.sh`, `package-windows-kit.sh`, `build-win.py`, `link-title.sh`). It needs nothing from `gen/` or the ROM.
- **First 62 tags** (Bekkler's tent, Truce): 30 flame, 4 lamp, 28 sunwindow. None on characters, plants, food, stoves, clocks
  or the gate's eyes.
- **Guardia Castle and its dungeon, 75 more tags:** 17 flame, 10 sunwindow, and four kinds of their own, set at the top of
  `lights.txt`: `lantern` (small, keeps off black), `duskslit` (a short amber ray from cell and stair windows), `breach`
  (daylight through the hole in the cell wall, straight down so that it stays in its cell) and `stainedglass` (the courtroom).
  The kitchen lamps are Truce's tiles and the braziers share tiles with Bekkler's tent. Left untagged on purpose: stoves and
  cooking fires, chips on the tables, the sky, the light strips beside doors.
- **Medina, no new tags:** its houses are built from Truce's tiles, so the shipped tags already light every lamp and window.
  All 32 frames of each capture were checked: nothing else is tagged. Left untagged on purpose: the yellow and orange sprays on
  the tables (flowers in vases, not flames), pies, plants, stoves, the desk lamp in 0x022 (not lit). Sunlight from the kitchen
  windows does fall on the food on the counters; that is wanted.
- **End of Time, 24 more tags:** 18 `portal` and 6 `lamppost`, two kinds of their own at the top of `lights.txt`. The portals glow
  by their own texels (`glow`), with `haze` 0: they touch corner to corner, so the renderer joins them into one box-shaped
  light, and any haze fills the gaps between them. The void stays slightly darker than without lights (mean about 7.5 of 255,
  against 8.4). Left untagged on purpose: the bucket that leads to the Day of Lavos, the bushes, the sparkles.
- **Crono's and Lucca's houses, no new tags:** built from Truce's tiles too. All 32 frames of each capture were checked. Left
  untagged on purpose: flowers in vases, stoves, clocks, mirrors, unlit desk lamps, flasks and Lucca's machines.
- **Leene Square and Guardia Forest, no tags:** outdoors in daylight, without lights. All 32 frames of 20 captures were checked.
  Left untagged on purpose: Lucca's idle Telepods in 0x008 (glass, domes, panel studs) and the black chest in 0x014.
- **Forest Ruins, 10 more tags:** the sealed blue pyramid, a kind of its own, `barrier`. The renderer already made it bloom; now it
  also casts a soft blue light around it. Its tiles are plain shapes, so all are tied to 0x02A (`ROOMONLY` in `tag.py`). Left
  untagged on purpose: the four eyes in the stone under it, the chest. Only seen sealed; not checked once the story opens it.
- **Zenan Bridge and Melchior's Cabin, no new tags:** the bridge's bright sky and its glint on the water are sky; the cabin is
  built from Truce's tiles.
- **Heckran Cave, 48 more tags:** its torches, as `flame`. The same torch on another background is made of other tiles, so each
  background needs its own box; `flames.py` finds those missed. Left untagged on purpose: the torches' baskets, the bright
  exit in 0x030, the green sparkle in 0x031, waterfalls, chests. Captured from every entrance and between, not against the full map.
- **Fiona's Shrine and the campfire in her forest, 67 more tags:** `campfire` (66, 0x1B4) darkens the scene less than `flame`, as the
  game already paints the firelight; it is tagged by exact colours, as the lit ground is nearly as bright. `shrinewindow` (1,
  0x039) is a straight shaft. One tile paints the windows, their shafts and the central beam, so only the panes' top row is
  tagged; the beam's top shares it. Left untagged on purpose: the golden head on the altar (it has eyes).
- **Porre, no new tags:** built from Truce's tiles.
- **Choras, West Cape, the Sun Shrine and Fiona's Forest, no new tags:** Choras is built from Truce's tiles, and the Sun Shrine's
  two torches are Heckran Cave's, tagged in every frame. All 32 frames of 16 captures were checked. Left untagged on purpose: the
  bright sky and its glint on the water at West Cape, the shaft of light in the shrine (the game already paints it), the
  torches' baskets, and the save point in the forest, like the sparkles before it. The shrine was only seen as the capture save
  has it, not at other points of the story.
- **Northern Ruins, 44 more tags:** blue torches and braziers, a kind of their own, `blueflame`. The torches share their tiles with
  the castle's warm ones, only in other colours, and were lit orange before. A later line wins over an earlier one for the same texel, so
  these lines come after `flame` and hold in the ruins' seven rooms only (`LOCS` in `tag.py`). Left untagged on purpose: the
  pale light painted on the pillars under the torches, chests.
- **Truce Canyon and Guardia Forest (Middle Ages), no tags:** outdoors in daylight. The canyon's time gate waits for the effects pass.
- **Truce (Middle Ages), 14 more tags:** the small windows as `sunwindow`, and the fireplaces as `hearth`, a softer `flame`. The other
  Middle Ages villages are likely built from the same tiles. Left untagged on purpose: the cooking fire and its pot, the
  flowers on the counters, clocks.
- **Manolia Cathedral, 34 more tags:** wall candles (`candle`), white windows (`nave`) and the stained glass. A layer of light lies
  over windows and candles, and its tiles come again in the shafts painted below, so only the tiles not found below a window
  are tagged (`NOSHAFT` in `tag.py`). The candles' tile is used twice, one above the other, so each candle also lights a few
  texels just above its flame. Fiona's Shrine's window tile is used here too; it is now tied to 0x039. Left untagged on purpose:
  the green sparkles, the organ. 0x083's top end was not seen: the PC build crashes when started there (`83 22 6`, `83 22 25`).
- **Zenan Bridge, Dorino, Denadoro Mountains, Porre and Fiona's Villa (Middle Ages), no new tags:** the houses use Middle Ages Truce's
  tiles, so its windows and fireplaces already light them; the bridge and the mountains are outdoors, without lights. All 32 frames
  of each capture were checked. Two log tiles of the fireplaces (`hearth`) are also painted under the cooking pots in 0x08A and
  0x09B; they are no longer tagged (`SKIP` in `tag.py`), so cooking fires stay dark. Left untagged on purpose: flowers in vases, pots,
  the mountains' white sky, rainbows and water, and the shaft of light over the sword in 0x097 (painted, its source is out of sight).
- **Cursed Woods, 6 more tags:** the candle in Frog's burrow (`tablecandle`), tied to 0x08D, as Guardia's dungeon loads two of its
  tiles too. The woods themselves have no lights.
- **Sunken Desert and Magic Cave, no new tags:** the desert has no lights. The cave's torches (0x0A4) are Heckran Cave's, tagged in
  every frame; 0x0A3 and 0x1B3 are outdoors. Left untagged on purpose: the bright exit in 0x0A4, chests.
- **Fiendlord's Keep, 57 more tags:** wall lamps (`keeplamp`), candelabra (`candelabra`), the small lights on the towers outside
  (`towerlight`, 0x0A5 only), and in the sanctum, 0x0AC, the blue flames (`fiendflame`) and the statue's two (`idolflame`). The
  sanctum's kinds have `glow` and `haze` 0: `glow` painted a tan rim on the flames, and the void must stay black. Its black is now
  0.00-0.01 of 255 on average, against 0.13-0.18 without tags, when the renderer put a grey smudge around each flame. Left untagged on
  purpose: chests, chains, eyes, sparkles, the moon, and the outer walls, which the game already paints lit.
- **The sanctum's hidden candelabra:** 0x0AC holds candelabra painted pure black, so `candelabra` holds in the seven rooms where they
  can be seen (`LOCS` in `tag.py`). **Not checked: the Magus fight.** If the room brightens there and the candles show, they give no
  light; adding `ac` to that list would light them in the dark walk too. The sanctum opens with a text box: press A before a picture.
- **Ozzie's Fort, no new tiles:** its candelabra are the Keep's four tiles, so its five rooms that show them (0x0B1, 0x0B3, 0x0B4, 0x0B7,
  0x0B8) joined `candelabra` in `LOCS`. Left untagged on purpose: chests, the winches, the blade.
- **Choras and the Sun Shrine (Middle Ages), no new tags:** Middle Ages Truce's tags light Choras' windows and fireplaces, and Heckran
  Cave's light the shrine's two torches. Left untagged on purpose: flowers in vases, food, clocks, the cooking fire in 0x0BC, the
  shrine's painted shaft of light and its sparkle.
- **Giant's Claw, 59 more tags:** green torches and braziers (`greenflame`) and tall windows (`clawwindow`), both held to the Claw's rooms by
  `LOCS`. The torches and windows share tiles with the castle's: the torches were lit orange, and the windows' slanted shafts fell
  into the black pits of 0x1EA. `clawwindow` is straight, soft and `solid` 1; the pits are now 0.10 of 255 on average, 6 at most. The caves,
  0x0C3-0x0C5, have no lights. Left untagged on purpose: the two gold ornaments hanging in 0x128 (no flame, not animated; the user's
  decision), the throne, eggs, the green glints on the pillars under the torches.
- **The Future's domes, 11 more tags:** the sealed doors' yellow emblem (`sealemblem`) and small teal lamps (`seallamp`), and the teal gauge on
  the Enertrons (`enertron`, 0x0D2, 0x0D6, 0x0E2), whose pods are dark. All doors share tiles; they are tagged in 0x0D0, where no fog lies
  over them. The emblem's `pool` is low on purpose: more turns the door's teal plate olive. The gauge's brightness varies without any tags
  too, so two pictures can differ. Left untagged on purpose: consoles and big monitors (still over 32 frames where measured, so idle), the
  sparkle on the console in 0x0D8, the Epoch, robots, the save point, and the time gate in 0x0E3 (effects pass). Not checked: every screen
  of 0x0D7, 0x0D9 and 0x0DD, and the domes at other points of the story, such as with the sealed doors open. `e2 56 20` starts a robot
  fight: use `e2 60 24` and `e2 60 32`.
- **Derelict Factory and Abandoned Sewers, 46 more tags:** lasers (`laser`), green lift pads (`liftpad`, also where they show through the
  gratings of 0x0EB), indicator LEDs and floor lamps (`led`), the sewers' tubes (`tubelamp`), the factory's orange lamps (`warnlamp`), and
  the lamps beside the gates (`gatelamp`). The lasers are painted into the rooms' own tiles, so `laser` and `gatelamp` have
  `color=auto`: the light follows the texels, red on a closed gate and teal on an open one. The sewers' `warnlamp` tiles and 0x0E7's
  `gatelamp` tiles are switched off, so both kinds hold only where they are lit (`LOCS` in `tag.py`); add a room there if its lamps are on. Left
  untagged on purpose: monitors, portholes, wall arrows and panel readouts (they never change), barrels, slime, chests, and the
  red floor strips, which pulse faintly (the user's decision). Not checked: the factory with its lasers off, where their light should
  fade with the beams, and every screen of the big rooms.
- **Geno Dome, 1 more tag:** built from the Factory's tiles, so its LEDs, lift pads and lasers were lit already. Its orange lamps and gate lamps
  are on, so its rooms joined `warnlamp` and `gatelamp` in `LOCS`. The new tile is the teal bar beside its gates, also found lit in the Sewers. The red lamp
  beside some gates pulses between red and orange, and its light follows. Left untagged on purpose: consoles, panel readouts, wall arrows, the white
  domes on the floors, robots, the doll, chests, slime, sparkles, the red floor strips, and the screens and beam of the scripted scene in 0x10C
  (effects pass). 0x07E has no doors: `7e 8 8` works, and starts a fight. Not checked: every screen of the big rooms.
- **0x07E's moving belt:** its lamps are tagged but hardly glow in the PC pictures. `track()` in `ps5_lightmap.c` follows a light only if it moves less than
  18 pixels between two drawn frames, else its fade-in starts again. The belt moves 12 a captured frame; at 1080p the PC build probably drops frames
  and passes 18. At full speed it should hold. **Look at it in the live test.**
- **Sun Temple, 8 more tags:** the small flames in the columns (`columnflame`). Left untagged on purpose: the bright floor and the glow it casts on the rails
  (the game already paints both; the user's decision), the amber caps on the wall ornaments (they never change), statues, the sparkle. The Son of
  Sun fight was not seen.
- **Death Peak and the Sun Shrine (Future), no new tags:** the peak is outdoors and its caves (0x107, 0x108) have no lights. The shrine's two torches are Heckran
  Cave's. Left untagged on purpose: eyes, save points, sparkles, berries, the shrine's painted shaft of light.
- **Site 16 and Site 32, no tags:** ruins outdoors, without lights. Left untagged on purpose: the jet bikes, sparkles, enemies.
- **Ioka, 49 more tags:** the huts' fires (`hutfire`), and at the feast (0x118) the torches (`feasttorch`) and the bonfire (`bonfire`). `hutfire` is weak on
  purpose, as the game already paints the firelight: with more `glow` and `haze` the logs turn pale yellow. The upper half of the bonfire's flame has no
  tile in the captures, so only its lower half is tagged; no seam shows. Left untagged on purpose: the lit stones round the fires, the meat, the soup in 0x118,
  statues, the daylight at the huts' doors and through the gap in 0x114's wall (still, and painted in the door's colours). The feast's camera is
  fixed, so all four captures show one view.
- **Reptite Lair, 6 more tags:** its torches, as `flame`, in 0x11B, 0x11C, 0x11F, 0x120 and 0x121; the other rooms seen have none. The baskets start one dark
  row below the flames. Left untagged on purpose: the baskets, the bright exit in 0x11B, nests, chests, enemies.
- **Mystic Mountains, Forest Maze, Hunting Range, Laruba Ruins and Dactyl Nest, no tags:** outdoors, without lights. Left untagged on purpose: the time gate in 0x110
  (effects pass), glints on water, orange flowers, the orange blocks in 0x11A, the sunset sky in 0x127.
- **Tyranno Lair, 26 more tiles:** the standing braziers (`lairflame`). The wall torches were lit already, by the castle's `flame` tags. The windows were too, but with
  Truce's slanted shafts, so 0x12C, 0x12E and 0x131 joined `clawwindow` in `LOCS`; that splits its ten lines in two. Giant's Claw is built from the lair's maps,
  with the same flame shapes in green: `lairflame` holds in the lair's rooms only, or the Claw's braziers turn orange. Tag braziers from open floor: before a wall
  the box also catches bright bone texels, which then glow on every wall. Left untagged on purpose: Azala, enemies, eggs, skulls, the save points. Not
  checked: the fights, and every screen of the big rooms.
- **Tyranno Lair Ruins and the Sun Shrine (Prehistory), no new tags:** the ruins have only a time gate (effects pass). The shrine's two torches are Heckran
  Cave's. Left untagged on purpose: the shrine's painted shaft of light.
- **Enhasa, Kajar and Zeal Palace, 11 more tags:** the candelabra (`zealcandle`) and the bright curtained windows (`zealwindow`). One halo tile holds the
  flames of every candelabrum, in Enhasa's and the palace's colours and in Kajar's, so one box does them all; it was taken over a dark table, as over a bright
  wall the halo's colours catch the wall too. `zealwindow` is straight, with little `haze` and `solid` 1, as the windows stand right beside the void. The sealed
  door in 0x149 has the Future domes' tiles and was lit already. Nothing here moves but people and effects, so `anim.py` does not find the lights. Left untagged
  on purpose: the red and blue orbs on the tables, books, the brass globes, the twinkling sparkles on the table in 0x168, the blue floor discs (still), Nus, plants, beds,
  the bright spots painted on the throne rooms' floors. For the effects pass: the Mammon Machine and its beam (0x14B), the moving red backdrops of 0x14B-0x14E.
  Not checked: other points of the story.
- **Skyway and Land Bridge, no tags:** the red circles are teleporters (effects pass): they pulse on the Skyway and are still on the Land Bridge, which is outdoors.
- **Antiquity's ground (Batch 2: Small Cave, Algetty, Terra Cave, Mudbeast Den, Mountain of Woe, Surviving Village, North Cape, Sun Shrine), no new tags:** the fires in the
  village's huts (0x1A9-0x1AB) are Ioka's, lit by `hutfire`, and the shrine's two torches are Heckran Cave's. In the huts the tags also stop the renderer's own
  bloom from spilling past the wall. The rest has no lights, and none of Zeal's tiles. Left untagged on purpose: the crystal in 0x18D, the bright exits in
  0x15F and the huts, pots, the yellow flowers and orange patches on the mountain, Nus, enemies, save points, sparkles, the shrine's painted shaft of light. For the
  effects pass: the pulsing blue spark in 0x15F (probably a time gate) and the shimmering shaft of light in 0x185. The void of 0x188-0x18B is not black: the
  game paints pale mist with a darker patch in the middle. 0x18D changes colour by itself, from deep blue to natural. Not checked: other points of the story.
- **Ocean Palace (Antiquity, Batch 3), 21 more tags:** the orbs over the doors (`palaceorb`, 5 tags: 0x195-0x197, 0x19C, 0x19D) and the bright bases of the teal tubes in the
  Mammon Machine's hall (`halltube`, 16 tags, 0x19F only, by `LOCS`). The orbs pulse between black and orange; `color=auto`, so the light follows, and two pictures
  can differ. It is built from the Sun Temple's tiles, so its column flames were lit already by `columnflame`; it has none of Zeal's tiles. The other rooms have no
  lights to tag. The void around the stairs of 0x199 (12.03 of 255, the game's own dark brown) and the elevator shaft, 0x1A1 (3.56), did not change. Left untagged on purpose:
  the gold lamps under the platforms of 0x194 and 0x199 (the Sun Temple has them too, so a tag without `loc=` reaches it; hardly any difference when tried; the user's
  decision), the bright floor, the amber caps, the tiny red wall LEDs (they blink, but are a few dull texels each, dozens at once; the user's decision), the blue and cyan
  floor discs in 0x196 and 0x19C (still), statues and their eyes, chests, enemies. For the effects pass: the Mammon Machine, the scripted scenes of 0x19F and
  0x1A6-0x1A7 with Lavos, the glowing globe in 0x194 (probably a teleporter), the save points. Not checked: the south part of 0x19F, where a text box stops the captures
  (seen in plain pictures only), 0x1A0 without its fight, other points of the story, and every screen of the big rooms.
- **Blackbird (Antiquity, Batch 4), 11 more tags:** the six engines seen from the air (`thruster`, 4 tags, 0x16E only, by `LOCS`), the small teal lights in the floor's conduits
  (`conduit`, 3 tags: 0x16F, 0x170, 0x171, 0x1BC) and the blinking red arrows beside the conveyors (`beltsign`, 4 tags: 0x170, 0x171). It shares no light tiles with the
  Future or any other area, only flat ones, so `warnlamp` and `gatelamp` do not apply. The engines' fire is see-through, and the sky's tiles count in it: a plain box tagged
  the whole sky, so `ONLY` in `tag.py` holds `thruster` to the fire's own four tiles. It has `pool` and `haze` 0: any light it cast stained the clouds peach. `conduit` has a fixed
  colour, as `auto` turned the lights green; they swing between teal and green by themselves, and are still on the bridge, 0x16F. The voids of 0x178, 0x16F and the holds did not
  change. Left untagged on purpose: the bright vents and hatches in the ducts, 0x178 (still, and the game already paints their light; the user's decision), the glowing canisters and
  the orange bars beside the arrows (still), consoles (some have a tiny pulsing light), turrets, guards, chests, the save point. Not checked: every screen of the big rooms, and other
  points of the story.
- **Black Omen, 60 more tags:** the pulsing green bands over the wall reliefs (`omenarc`, 8 tags: 4 tiles, split in two lines each for nine rooms, by `LOCS`), the pulsing orange
  orbs in the alcoves (`omenorb`, 4 tags: 0x1C2, 0x1C3), the glowing pipes in the shafts (`omenpipe`, 33 tags: 0x134, 0x135, 0x137, 0x138, 0x144, 0x146, by `LOCS`) and the bright bases of
  the capsules and small tubes in 0x1C3 (15 tags; Ocean Palace's `halltube`, whose `LOCS` now names 0x1C3 too). It is built mostly from the Sun Temple's and Ocean Palace's tiles, so
  its column flames and door orbs (0x13C, 0x13D, 0x141-0x143) were lit already; it has none of Zeal's lights. At most 0.18% of the dark texels became visibly brighter in the final
  pictures. A box round a pipe caught two of Crono's own tiles, which showed as 5 tagged texels in nearly every room of the game: they are in `SKIP` in `tag.py`, and `where.py`
  after tagging finds such a mistake. 0x064's walls scroll, so its two pictures never match. Left untagged on purpose: the circuit floors and the reliefs' orange caps
  (both pulse; the user's decision), the same green bands in Ocean Palace's 0x19F (the user's decision), chests, rail glints, the globes outside (0x1C1; still). For
  the effects pass: the yellow beam pads (0x061, 0x062), the purple glow in 0x060, Queen Zeal, the Lavos figure in 0x1C3, the save points. Not checked: every screen of the big rooms,
  the fights, and other points of the story.
- **Lost Sanctum, Prehistory side (Batch A: Mount Emerald, Primeval Fortress, Great Southern Swamp, Winding Passage, Lightless Cave, Village, Millennia Wood), 32 more tags:** the
  fortress is the Tyranno Lair's tiles: its wall torches were lit already by the castle's `flame` tags, its standing braziers (0x225-0x228) joined `lairflame` in `LOCS` (26 tiles, now
  two lines each), and the throne hall's windows (0x22B) `clawwindow`, as they had Truce's slanted shafts. Winding Passage's torches are the Reptite Lair's in lime and were lit orange:
  `cavetorch` (4 tags, 0x242 only). Two more of the lair's flame tiles are bare rock there; `unlit` (2 tags), a kind without any light, switches them off. The other rooms have no
  lights. Left untagged on purpose: the bright exits in 0x242 and 0x247 (still), the torches' baskets, thrones, skulls, eggs, enemies, chests, the orange blocks and flowers, the egg in 0x217, glints on
  water, save points. For the effects pass: the shimmering shaft of light in 0x28D, the blue sparkle in 0x24B. 0x244 is black by itself, Crono apart, and walking on leads
  to 0x242. Not checked: the fights and scenes (0x22B opens with a text box), every screen of the big rooms, and other points of the story.
- **Lost Sanctum, Middle Ages side (Batch B: Mount Emerald, Great Bridge, Tower of the Ancients, Southern Glade, Winding Passage, Lightless Cave, Village, Millennia Wood), 4 more tags:** the
  tower is built from Fiendlord's Keep: its wall lamps were lit already by `keeplamp`, and its candelabra (0x234, 0x23A, 0x23E, 0x23F, 0x28C) joined `candelabra` in `LOCS`, now 17 rooms, so
  three lines a tile. **0x245 has 0x242's map and tiles, but not its colours:** its torches are orange, and the two tiles that are bare rock in 0x242 are the tips of
  its flames. The shipped `flame` tags fit as they are, so it must not join `cavetorch` or `unlit`. The torches of the cave 0x29C were lit already too. The other rooms have no
  lights. Left untagged on purpose: chests, the purple windows, the pale bars on the bridge's towers (masonry), the bright exits in 0x245 and 0x249, flowers, mushrooms, the still pale patches painted on
  the tower's floors, save points. For the effects pass: the shaft of light in 0x28E. 0x28C plays a scene and is gone after about 18 seconds, before `cap.sh` captures: it was seen in pictures
  from 15.5 seconds on, with both its candelabra lit, but not captured. Not checked: the fights, every screen of the big rooms, and other points of the story.
- **Dimensional Vortex, Batch 1 (Planar Interstice, Strath, Hallowed Falls, Ancient Keep, Curious Village, Nameless Cave, Frozen Cliffs), no new tags:** the Ancient Keep's blue torches
  share tiles with the castle's warm ones and were lit orange, so 0x256 joined `blueflame` in `LOCS`. **`blueflame` now names exactly 8 rooms, the most one line takes;** `tag.py` splits it by itself
  if another room joins, and the number of tags then goes up (none of Batch 3's did). Truce's tags light the Curious Village's lamps. The other rooms have no lights. Left untagged on purpose: the Planar Interstice's
  circuit floors (like the Black Omen's; the user's decision) and wall panels, flowers in vases, stoves and food in the village, the Keep's blue patterned pillars (still), pale floor markings, armour statues,
  enemies, save points. Fog drifts over the Planar Interstice, Hallowed Falls and the Nameless Cave, so `anim.py` is no use there and two pictures never match. Not checked: the fights, other points of the
  story, every screen of the big rooms, and **the rest of the Planar Interstice: its view was the same from every position tried**, so anything beyond it, such as past the door at the top, is unseen.
- **Dimensional Vortex, Batch 2 (Volcano, Temporal Research Lab, Twilight Grotto), 46 more tags:** the Volcano's lava (`lava`, 22 tags, by `LOCS` in 0x260-0x263, 0x266, 0x267 and 0x28F) and its moving fires
  (`lavaflame`, 24 tags, 0x266 and 0x28F only). The fires roam near Crono and are probably enemies; they are lit all the same, as they are plain flames (the user's decision). The rock's glowing crust has the lava's colours, so `ONLY`
  in `tag.py` holds `lava` to the lava's own full tiles. `lava` is weak on purpose, see "A big light is a box" below. 0x264 and 0x265 have no lights. The Lab is built from the Factory's and Geno Dome's tiles, so its green pads,
  floor LEDs and door panels were lit already (`liftpad`, `led`, `laser`). The teal bar on the wall of 0x26F is Geno Dome's `gatelamp` tile; 0x26F joined its `LOCS` with Batch 3. The Grotto's three rooms are one map in three colours; its green patches are dull, rippling pools under mist, so they have no tags, and `anim.py` is no use there. At most 0.36% of the dark
  texels became visibly brighter in the final pictures. Left untagged on purpose: the bright exit in 0x260 (still), the glowing rock, the Lab's red floor strips, dull red grating dots, the monitor in 0x26E and item sparkles, chests, enemies. For the
  effects pass: the electric arc in 0x26F. Not checked: the fights (0x26B and 0x26E open with a text box), other points of the story, and every screen of the big rooms.
- **Dimensional Vortex, Batch 3 (the 28 rooms that use earlier areas again, with the three Dreamscapes), 71 more tags:** 0x278's windows joined `clawwindow`, 0x281's candelabra `candelabra`, 0x27D, 0x293 and 0x294 `warnlamp`,
  0x294 (and the Lab's 0x26F) `gatelamp`; the last two now take two lines a tile. The cathedral's candles are one flat tile, so 0x273 has a line of its own. **0x288 is neither 0x242 nor 0x245:** it has Heckran Cave's animated torch tiles, in lime, behind
  drifting mist. It joined `cavetorch` with boxes of its own; `unlit` is not needed. 0x27E's column flames are the Sun Temple's in green (`columngreen`); its door orbs follow by `color=auto`. The Castle and Household Dreamscapes are sepia: their
  windows (`dreamwindow`) and the wall lamps of 0x287 (`dreamlamp`) are warm, with `solid=1`, as the plain window and lamp kinds spilled into the void. Lit already: the torches of 0x282, 0x285 and 0x27B, 0x27B's window, 0x27C's tubes and LEDs.
  The other rooms have no lights. Left untagged on purpose: **0x27C's `warnlamp` (switched off, do not add it)**, the thin slits beside 0x27B's stairs, the bright exit in 0x282, the banner poles in 0x286, floor strips, chests, enemies, save points.
  0x27D rides its belt into 0x293 before `cap.sh` captures, so `c27d_*` show 0x293; 0x27D was seen in pictures only, in its fight. 0x273 crashes the PC build at `16 16`, `8 22`, `24 12` and `24 28`, 0x282 gave no capture at `16 16` and `28 5`. At most 0.5% of the
  dark texels became visibly brighter, but for 0x288 (1.6%, its mist moves), 0x285 (1.8%, its own dark stone) and the moving belts. Not checked: the fights, other points of the story, and every screen of the big rooms.
- **The finale and the named rooms without an era (18 rooms), 95 more tags:** the strings of coloured bulbs over Leene Square by night (`festoon`, 85 tags, 0x051 only, by `LOCS` and `ONLY`), and Crono's house in its scripted
  scene (0x18F), whose window and lamp joined `dreamwindow` and `dreamlamp` (10 more lines), as did the lamp of 0x159: the scene turns sepia, and the plain kinds' white shaft and lamp light spilled into the void. The torches of the Arena of the
  Ages (0x29B) are the castle's, lit already. The other rooms have no lights to tag. `festoon` has `solid=0` and nearly no `pool` on purpose, see "At most 64 lights" below. Left untagged on purpose: the dark windows of 0x057, the sparkles and hearts in 0x051, stoves,
  flasks, clocks, the bright green floor in 0x1DA (still), save points. For the effects pass: the moving backdrop and the gate of 0x24F, the Dream Devourer and the gate in 0x250, the Telepods and the gate of 0x055, the
  red eruption in 0x056. 0x251 is black but for Magus. 0x0CC, 0x10E, 0x1AD and 0x252 are scenes that fade to black: 0x0CC gave no capture and 0x1AD a black one, and both were seen in pictures only. 0x0FC, 0x10E and 0x057 play under the
  credits. Not checked: every screen of the big rooms, the fights, and the rest of each scene.
- **Flat tiles are tied to their room:** a tile of one colour index is loaded almost everywhere. One portal tile was tagged
  without `loc=`, as its blending hid that it is flat; it now has a line each for 0x054 and 0x1D0. `tag.py` knows flat tiles by hash.
- **No light through a sprite in front of it** (`video.c`, in the patch): a tagged layer under a blended one gives light only if
  it has at least a quarter share (`weight2` 4 of 16). Before, a portal lit the outline of Robo standing before it.

#### At most 8 rooms on a tile line

The game reads at most 8 rooms in one `loc=` (`LmTag.locs[8]` in `ps5_lightmap.c`). It **leaves out the whole line** if there are more, so the
light goes dark in every room it names, not only in those past the eighth. Ozzie's Fort made `candelabra` twelve rooms long and hit this.

- `tag.py` now splits a longer list by itself into several lines for the same tile, 8 rooms each. Write `LOCS` as long as needed.
  By hand, split it the same way: lines for one tile add up. A split counts as more tags (`candelabra`: 4 tiles, 12 lines).
- A light's own values have limits too (`radius` 4-300, for one). A value outside them leaves out the `light` line and every tile line of that kind.
- The overlays (`marks.png`, `marked.py`) and `frames.py` do **not** know the limit and show such a tag as good. Only the game tells: after
  `ba.sh`, its line `lights: ... tiles, ... tags` must not end in `(some lines left out)`, and its tags must equal those `tag.py` printed. `run/after-*/out.txt`
  names the lines left out.

#### Never `pool=0` on a kind that blooms beside black

`solid=1` does not guard the bloom by itself. `hd2d_composite.frag` multiplies the bloom by `seen`, which keeps it off black only by the share in the mask atlas' alpha, and
`ps5_lightmap.c` works that share out as solid light / all cast light. With `pool=0` nothing is cast, the share is 0, and the bloom falls on black unguarded.

- Give the kind a small `pool`, about 0.15-0.2, and a `radius` wider than its bloom: the guard reaches only as far as the cast light. The cast light itself adds nothing on black, as it multiplies the picture.
- Measured on the Omen's pipes in 0x135, dark texels more than 8 brighter: 6.3% with `glow=0.7 pool=0.2 radius=20`, 12.3% with `glow=0.3 pool=0 radius=12`, 0.6% with `glow=0.3 pool=0.15 radius=56`,
  0.16% with `glow=0.2 pool=0.2 radius=64`, which ships.
- `thruster` has `pool=0` on purpose: the engines stand before a bright sky, not black, and any cast light stained the clouds.

#### At most 64 lights cast light at once

`track()` in `ps5_lightmap.c` follows 64 lights (`LIGHTS_MAX`), found from the top of the picture down; the rest cast nothing. 0x051 shows hundreds of bulbs. The bloom has no such limit, as it works by texel.

- For such a crowd let `glow` do the work and keep `pool` tiny (`festoon`: 0.02), or only the top of the picture casts light, and it jumps as the camera scrolls.
- `solid=1` guards the bloom only where light is cast, so the bottom of the picture bloomed more than the top. `festoon` has `solid=0`, which is even; that is safe only because no void shows in 0x051.

#### A big light is a box

`grow()` in `ps5_lightmap.c` joins all touching texels of a kind into one light, and `light_pool()` lights from the **box around it**, not from its shape. A lava lake with bays and islands is one box as big as the lake,
and it changes as the camera scrolls.

- Everything inside the box gets the full `pool`, rock and islands too. Keep `pool` low (`lava`: 0.45, `glow` 0.04, `haze` 0): the lava brightens a little, the rock beside it barely, and no edge of the box shows.
- More `glow` also washes out the ripples, as the lava is nearly full bright by itself.

#### Two traps in the tagging scripts

- **Names in `lights_def.py` are shared:** a new predicate with an old one's name changes the old kind's tags. `blaze` did so to `idolflame`. After tagging, `diff OLD.txt ps5/lights.txt | grep '^<'` must show only lines you meant to change.
- **Crono in the box:** a fire's colours are also those of Crono's face and hands. Take the box where nobody stands (`lavaflame` comes from 0x28F alone) and let `LOCS` name the other rooms.

- **Mist in the box:** where mist drifts over a light, a colour predicate tags the mist's tiles too, and they cover the room. For a known light in other colours, name the kind in `RECOLOR` in `tag.py`: it takes only tiles that have the old kind, with exactly its texels.

#### Checked, and not checked

- The PS5 build compiles and links cleanly with this code. **It has not run on a console: 60 fps frame pacing needs a live
  test.** On a PC, 45 lights at once cost about 2-2.3 ms of CPU a frame, against 0.7 ms before the haze.
- Both Builder Kits of v0.5.3 were packaged and built end to end; each puts this `lights.txt` beside `eboot.bin`.
- The Windows kit fails at signing when run from a `\\wsl.localhost\` path. Use a normal Windows folder.

### The PC workflow

Step by step, with what to run when: [LIGHTS.md, section 2](LIGHTS.md#2-how-to-change-lights).

`build/pc-capture/` is a headless Linux build of the same patched game, with the real renderer and light map on software Vulkan
(lavapipe). It is git-ignored and **exists only on the development PC: do not delete it, do not commit it, and do not build it
again from scratch.** `lights_def.py`, the source of every shipped tag, is there too.

Run these from the root of the repository, with `W=build/pc-capture`. `loc` is a location id in hex; `x y` are tiles of 16 pixels.

| Command | What it does |
|---|---|
| `python3 $W/regions.py [WORD]...` | Lists era, area, location ids and save points (`id x y`: safe places to start) |
| `python3 $W/exits.py 15 1d` | Lists where the game itself enters those locations, as `id x y` for the next two commands, and each room's own doors |
| `bash $W/scout.sh "1d 13 10" "47 17 32"` | Starts the game there and takes two plain pictures each: `run/scout.png` |
| `bash $W/cap.sh "1d 13 10"` | Captures the room: `run/c1d_13_10/light_captures/*.elc` |
| `python3 $W/elc.py` | Lists the captures. Like the next command it loads all of them, and with 1,249 that took 26 GB of memory: use `crop.py` and `chk.py` instead |
| `python3 $W/elc.py OUT.png COLS MUL NAME[@x,y,w,h[,shot]]...` | Shows captures or crops enlarged, to find box coordinates |
| `python3 $W/crop.py OUT.png COLS MUL NAME@x,y,w,h[,shot]...` | The same crops, but reads only the captures named: much faster |
| `python3 $W/tag.py [NAME@x,y,w,h]...` | Writes `ps5/lights.txt` in full from `lights_def.py` and every capture; overlay in `run/marks.png`, crops in `run/zoom.png`. About 45 s for 650 captures, 2 minutes for 1,500; with `MARK=0` before it, it skips `marks.png` and takes a few seconds: run it in full once the boxes are final |
| `python3 $W/dump.py NAME@x,y,w,h` | A box's colours as hex text, to write a predicate |
| `python3 $W/marked.py OUT.png COLS MUL NAME[@x,y,w,h]...` | The overlay of the shipped tags for the captures named only. Under a second |
| `python3 $W/frames.py NAME...` | Checks all frames of a capture: kinds present, and texels tagged only after the first frame |
| `python3 $W/anim.py OUT.png NAME...` | Captures with every texel that changes over the 32 frames in magenta: shows at once what is live. No use where fog drifts |
| `python3 $W/blink.py NAME@x,y,w,h...` | How much the colours in a box change over a capture's frames: tells a live, blinking lamp from an idle console. Drifting fog adds small changes |
| `python3 $W/live.py NAME[@x,y,w,h]...` | Groups the texels that change over a capture's frames: box, size and colours over time. Shows whether a light pulses or a wall LED only blinks |
| `python3 $W/who.py KIND NAME...` | Which tile of a kind shows where in a capture: finds the tile that also marks something else |
| `python3 $W/where.py KIND...` | Every capture in which a kind's tags show, with the number of texels: has a new tag reached another room? About 10 s |
| `python3 $W/last.py OLD.txt [NAME]...` | Every capture in which a light's kind differs between an older light file and `ps5/lights.txt`: has a new tag changed another room? Copy the file before tagging. About 20 s |
| `python3 $W/void.py NAME...` | After `ba.sh`, for its rooms: how dark places changed. Is black still black? |
| `bash $W/capall.sh "7f 8 25" ...` | `cap.sh` for any number of rooms, four at a time |
| `python3 $W/chk.py NAME...` | After `capall.sh`: did each capture reach its room? Names those missing or in the wrong room |
| `python3 $W/anyroom.py NAME...` | Tagged tiles in these captures whatever their `loc=`: would a room-scoped kind apply here too? And which other rooms share the area's tiles |
| `python3 $W/flames.py` | Lists flames in the Heckran Cave captures and how much of each is tagged; edit it for other areas |
| `bash $W/ba.sh subtle "torch 1b2 16 16" "inn c 56 10"` | 1080p, xBRZ 4x, without and with the lights: `run/ba-subtle.png` |
| `python3 $W/px.py FILE.bmp x,y...` | Colours at points: is black still black? |
| `bash $W/rebuild.sh` | Rebuilds the PC game after a change to `ps5_lightmap.c` or `ps5_hd2d.c`. For shaders run `ps5/tools/build-shaders.sh` first |

#### One area, step by step

1. `regions.py` for the ids, `exits.py` for real coordinates. No exit leads to a room entered from the world map (most of
   Medina): try a few tiles inside its own doors, which `exits.py` also lists, with `scout.sh`. Up to four rooms at once.
2. `cap.sh` straight at those coordinates, four at a time. A big room needs several positions; a capture covers what the camera sees.
3. Find each light with `elc.py`. Add a line to `L` in `lights_def.py`:
   `('c1d_13_10','flame','Torches (Guardia dungeon)',fire,[(x0,y0,x1,y1),...])`. The predicate only trims the box to the light:
   `fire`, `pane` and `globe` exist; write another where they do not fit.
4. `tag.py`, then look at `run/marks.png` whole and `run/zoom.png` close up. Magenta anywhere but on a light is a mistake.
   A tag holds wherever its tile is used, so look at the rooms done before as well.
5. `ba.sh subtle` for the before and after pictures. Check dark places with `px.py`.
6. With the user's approval, commit `ps5/lights.txt` and mark the area below.

#### Good to know

- **How the warp works:** `warp.py` edits a copy of `base.sav`: save slot at 0x28; location (u16) at +0x428 and +0x434, X at
  +0x42A, Y at +0x42B; checksum (u32) at +0 is the sum of bytes +4 to +0x27FF. The scripts then load that save with timed keys;
  the room is up after about 16 seconds.
- **Room exit table:** the ROM file `PS_BIN/K_NEW3.BIN` holds every room's exits at 0xF386: 513 u16 offsets from the table's
  start, one per location (0x000-0x1FF, and the end), then 7-byte records: x, y, size and direction, u16 target (low 9 bits: the
  location), target x, target y. `exits.py` reads it. Entries from the world map are not in it. The rooms new in the DS version (0x214 and up) are not in it.
- **`tag.py` is fast because** it reads captures in six processes and skips rows unchanged since the frame before. The first
  version took a minute; its `lights.txt` was byte for byte the same.
- **A text box hides lights from captures too:** a torch in the band described under "Still open" shows no magenta although its
  tile is tagged. Check another room with the same tile before adding tags.
- **Story-gated rooms** load black or play a scene. Crono's ground floor (0x001) has to be played into from a save state:
  `python3 $W/play.py "c1st|9||x3.state|6000:2000|EGG_WIN=640|lighttools=capture"`. `EGG_AUTOKEYS` entries are
  `ms:KEY:held ms`; `ms:SAVESTATE:100` with `EGG_STATE_SAVE_TO=name.state` makes a new state.
- **At most four games at once.** A long `capall.sh` goes in one background command: a second one started before it ends makes eight. With eight the timed keys are missed, and so they are when `tag.py` runs beside them. The first two rooms
  of `ba.sh` sometimes miss them anyway (the picture shows the load menu): run those again, not first.
- **Names in `run/` that start with `c` are captures.** `tag.py` reads all of them, and `lights_def.py` needs every one it
  names. Also keep `app0`, `a` (the link to the ROM) and `*.state`. The rest of `run/` can go at any time.
- **After pulling a new `egg-of-time.patch`:** back up your own edits in `../egg-of-time` before moving it to the new patch, then
  build with `ps5/tools/build.sh`.

### Where it stands

| Area | Locations | State |
|---|---|---|
| Norstein Bekkler's tent (torch room), Present | 0x1B2 | **Complete** |
| Truce house interiors, Present | 0x00C-0x012 | **Complete** |
| Guardia Castle, Present and Middle Ages | 0x015-0x01B, 0x026, 0x1B6, 0x1B8-0x1B9, 0x1E6-0x1E9; 0x078-0x07C, 0x1D4, 0x1E0 | **Complete** |
| Guardia dungeon ("Prison Towers"), Present | 0x01C-0x01E, 0x047-0x048, 0x04B | **Complete** (0x01C and 0x04B are outdoors, without lights) |
| Medina, Present | 0x01F, 0x021-0x024, 0x027 | **Complete** (0x01F is outdoors, without lights; its south end was only looked at, not captured) |
| End of Time | 0x1D0-0x1D1, 0x1D9, 0x054 | **Complete** (0x1D1, Spekkio's room, and 0x1D9, the Epoch, have no lights) |
| Crono's house, Present | 0x001-0x002 | **Complete** |
| Lucca's house, Present | 0x003-0x004, 0x009-0x00A | **Complete** (0x003's stair hall has no lights) |
| Leene Square, Present | 0x005-0x008, 0x1B7 | **Complete** (outdoors, without lights) |
| Guardia Forest, Present | 0x013-0x014 | **Complete** (outdoors, without lights) |
| Zenan Bridge, Present | 0x020 | **Complete** (outdoors, without lights) |
| Melchior's Cabin, Present | 0x028-0x029 | **Complete** |
| Forest Ruins, Present | 0x02A | **Complete** (with the pyramid sealed) |
| Heckran Cave, Present | 0x02F-0x031 | **Complete** (0x031 has no torches) |
| Porre, Present | 0x032-0x038 | **Complete** |
| Fiona's Shrine and the campfire scene, Present | 0x039, 0x1B4 | **Complete** |
| Choras, Present | 0x03A-0x03B, 0x03D-0x03E | **Complete** |
| West Cape, Present | 0x03F | **Complete** (outdoors, without lights) |
| Sun Shrine, Present | 0x040 | **Complete** |
| Fiona's Forest, Present | 0x053 | **Complete** (outdoors, without lights) |
| Northern Ruins, Present | 0x041-0x046, 0x049 | **Complete** |
| Truce Canyon, Middle Ages | 0x070-0x071 | **Complete** (outdoors, without lights; the time gate is for the effects pass) |
| Truce, Middle Ages | 0x072-0x076 | **Complete** |
| Guardia Forest, Middle Ages | 0x077 | **Complete** (outdoors, without lights) |
| Manolia Cathedral, Middle Ages | 0x081-0x084, 0x0C6-0x0CB | **Complete** (0x083's top end not seen) |
| Zenan Bridge, Middle Ages | 0x085-0x087 | **Complete** (outdoors, without lights) |
| Dorino, Middle Ages | 0x088-0x08B | **Complete** |
| Cursed Woods, Middle Ages | 0x02B, 0x08C-0x08D | **Complete** (only 0x08D, Frog's burrow, has a light) |
| Denadoro Mountains, Middle Ages | 0x08E-0x097 | **Complete** (without lights; the big maps were checked at several positions, not every screen) |
| Porre, Middle Ages | 0x098-0x09D | **Complete** |
| Fiona's Villa, Middle Ages | 0x09E | **Complete** |
| Sunken Desert, Middle Ages | 0x09F-0x0A1 | **Complete** (without lights) |
| Magic Cave, Middle Ages | 0x0A3-0x0A4, 0x1B3 | **Complete** (only 0x0A4 has lights) |
| Ozzie's Fort, Middle Ages | 0x0B1-0x0B5, 0x0B7-0x0B8 | **Complete** (0x0B2 and 0x0B5 have no lights) |
| Choras, Middle Ages | 0x0B9-0x0BE | **Complete** |
| Sun Shrine, Middle Ages | 0x0BF | **Complete** |
| Giant's Claw, Middle Ages | 0x06D-0x06F, 0x0C3-0x0C5, 0x128-0x129, 0x1EA | **Complete** (big rooms were checked at several positions, not every screen) |
| Fiendlord's Keep, Middle Ages | 0x07D, 0x0A5-0x0B0, 0x1BE-0x1BF, 0x1D5-0x1D7; 0x02E, 0x03C | **Complete** (the Magus fight not seen; big rooms were checked at several positions, not every screen) |
| Bangor Dome, Future | 0x0D0-0x0D1 | **Complete** (0x0D1 has no lights) |
| Trann Dome, Future | 0x0D2-0x0D3 | **Complete** (0x0D3 has no lights) |
| Arris Dome and its substructure, Future | 0x0D6, 0x0D7-0x0DD, 0x158 | **Complete** (only 0x0D6 and 0x0D9 have lights; 0x0D7, 0x0D9 and 0x0DD were checked at several positions, not every screen) |
| Proto Dome, Future | 0x0E2-0x0E3 | **Complete** (0x0E3's time gate is for the effects pass) |
| Keeper's Dome, Future | 0x0F1-0x0F3 | **Complete** (0x0F3, the Epoch's hangar, has no lights; sealed doors not seen open) |
| Site 16, Future | 0x0D4-0x0D5 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Site 32, Future | 0x0DF-0x0E1 | **Complete** (outdoors, without lights; 0x0E0 was checked at several positions, not every screen) |
| Derelict Factory, Future | 0x0E4-0x0EB, 0x103, 0x1B5 | **Complete** (not seen with its lasers off; big rooms were checked at several positions, not every screen) |
| Abandoned Sewers, Future | 0x0EC-0x0ED | **Complete** (checked at several positions, not every screen) |
| Geno Dome, Future | 0x07E-0x080, 0x0F8-0x0FA, 0x100-0x102, 0x10B-0x10D | **Complete** (big rooms were checked at several positions, not every screen; 0x07E's lamps need the live test) |
| Death Peak, Future | 0x0F4-0x0F7, 0x104, 0x106-0x109, 0x1EF | **Complete** (without lights; checked at several positions, not every screen) |
| Sun Temple, Future | 0x0FB | **Complete** (the Son of Sun fight not seen) |
| Sun Shrine, Future | 0x0FF | **Complete** |
| Mystic Mountains, Prehistory | 0x110-0x112 | **Complete** (outdoors, without lights; the time gate is for the effects pass) |
| Ioka, Prehistory | 0x113-0x118 | **Complete** (0x117, the village by day, has no lights) |
| Forest Maze, Prehistory | 0x119-0x11A | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Reptite Lair, Prehistory | 0x0DE, 0x11B-0x122 | **Complete** (0x0DE, 0x11D, 0x11E and 0x122 have no lights; big rooms were checked at several positions, not every screen) |
| Hunting Range, Prehistory | 0x123 | **Complete** (outdoors, without lights; checked at several positions, not every screen, and not in the rain) |
| Laruba Ruins, Prehistory | 0x124 | **Complete** (outdoors, without lights; checked at two positions) |
| Dactyl Nest, Prehistory | 0x125-0x127 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Tyranno Lair, Prehistory | 0x12A-0x131, 0x1AE | **Complete** (0x12A and 0x12D are outdoors, without lights; the fights not seen; big rooms were checked at several positions, not every screen) |
| Tyranno Lair Ruins, Prehistory | 0x133 | **Complete** (without lights; the time gate is for the effects pass) |
| Sun Shrine, Prehistory | 0x147 | **Complete** |
| Enhasa, Antiquity | 0x163, 0x169 | **Complete** |
| Kajar, Antiquity | 0x165-0x168 | **Complete** |
| Zeal Palace, Antiquity | 0x148-0x14E, 0x191-0x193 | **Complete** (0x14A-0x14E, 0x192 have no lights to tag; the Mammon Machine is for the effects pass; 0x191 was checked at several positions, not every screen) |
| Skyway, Antiquity | 0x151, 0x162, 0x164 | **Complete** (without lights; the teleporters are for the effects pass) |
| Land Bridge, Antiquity | 0x150, 0x160-0x161 | **Complete** (outdoors, without lights; the teleporters are for the effects pass) |
| Small Cave, Antiquity | 0x15F, 0x185 | **Complete** (without lights; the blue spark and the shaft of light are for the effects pass) |
| Algetty, Antiquity | 0x17C-0x180 | **Complete** (without lights) |
| Terra Cave, Antiquity | 0x182 | **Complete** (without lights) |
| Mudbeast Den, Antiquity | 0x184 | **Complete** (without lights; checked at several positions, not every screen) |
| Mountain of Woe, Antiquity | 0x188-0x18B, 0x18D | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Surviving Village, Antiquity | 0x1A8-0x1AB | **Complete** (0x1A8 is outdoors, without lights) |
| North Cape, Antiquity | 0x1AC | **Complete** (outdoors, without lights) |
| Sun Shrine, Antiquity | 0x0FD | **Complete** |
| Ocean Palace, Antiquity | 0x194-0x1A2, 0x1A6-0x1A7 | **Complete** (only 0x195-0x197, 0x19C, 0x19D and 0x19F have lights to tag; the Mammon Machine and Lavos are for the effects pass; 0x19F's south part not captured, 0x1A0 seen only in its fight; big rooms were checked at several positions, not every screen) |
| Blackbird, Antiquity | 0x16A-0x178, 0x1BA-0x1BD, 0x1DE, 0x1E1-0x1E5 | **Complete** (only 0x16E-0x171 and 0x1BC have lights to tag; the vents of 0x178 stay dark; 0x170, 0x171 and 0x178 were checked at several positions, not every screen) |
| Black Omen | 0x060-0x065, 0x134-0x146, 0x1C1-0x1C3 | **Complete** (0x060, 0x063-0x065, 0x136, 0x13B, 0x13E-0x140 and 0x1C1 have no lights to tag; the beam pads, Queen Zeal and the Lavos figure are for the effects pass; the fights not seen; big rooms were checked at several positions, not every screen) |
| Mount Emerald, Prehistory | 0x214-0x217 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Primeval Fortress, Prehistory | 0x21C-0x22B | **Complete** (0x21C is without lights, 0x224 and 0x229 are outdoors without lights; the fights not seen; big rooms were checked at several positions, not every screen) |
| Great Southern Swamp, Prehistory | 0x240 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Winding Passage, Prehistory | 0x242 | **Complete** (checked at several positions, not every screen) |
| Lightless Cave, Prehistory | 0x243-0x244 | **Complete** (without lights; 0x244 is black) |
| Village, Prehistory | 0x247-0x248, 0x28D | **Complete** (without lights; the shaft of light in 0x28D is for the effects pass) |
| Millennia Wood, Prehistory | 0x24B | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Mount Emerald, Middle Ages | 0x218-0x21B, 0x29C | **Complete** (only 0x29C, a cave, has lights; the rest is outdoors, checked at several positions, not every screen) |
| Great Bridge, Middle Ages | 0x22C-0x22E | **Complete** (outdoors, without lights; checked at two positions a room) |
| Tower of the Ancients, Middle Ages | 0x22F-0x23F, 0x28C | **Complete** (0x28C seen in pictures only, not captured; the fights not seen) |
| Southern Glade, Middle Ages | 0x241 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Winding Passage, Middle Ages | 0x245 | **Complete** (orange torches, not lime; checked at several positions, not every screen) |
| Lightless Cave, Middle Ages | 0x246 | **Complete** (without lights) |
| Village, Middle Ages | 0x249-0x24A, 0x28E | **Complete** (without lights; the shaft of light in 0x28E is for the effects pass; 0x249 was checked at several positions, not every screen) |
| Millennia Wood, Middle Ages | 0x24D | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Planar Interstice, Dimensional Vortex | 0x253, 0x295-0x296 | **Complete** (without lights to tag; only one view seen, the same from every position tried) |
| Strath, Dimensional Vortex | 0x254 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Hallowed Falls, Dimensional Vortex | 0x255 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Ancient Keep, Dimensional Vortex | 0x256 | **Complete** (checked at several positions, not every screen; the fights not seen) |
| Curious Village, Dimensional Vortex | 0x257-0x258 | **Complete** |
| Nameless Cave, Dimensional Vortex | 0x259, 0x297-0x298 | **Complete** (without lights; checked at several positions, not every screen) |
| Frozen Cliffs, Dimensional Vortex | 0x25A-0x25F | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Volcano, Dimensional Vortex | 0x260-0x267, 0x28F | **Complete** (0x264 and 0x265 have no lights; checked at several positions, not every screen; the fights not seen) |
| Temporal Research Lab, Dimensional Vortex | 0x268-0x26F | **Complete** (the electric arc in 0x26F is for the effects pass; checked at several positions, not every screen; the fights not seen) |
| Twilight Grotto, Dimensional Vortex | 0x270, 0x299-0x29A | **Complete** (without lights; checked at several positions, not every screen) |
| Dactyl Nest, Dimensional Vortex | 0x271 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Mountain of Woe, Dimensional Vortex | 0x272 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Manolia Cathedral, Dimensional Vortex | 0x273 | **Complete** (checked at several positions, not every screen) |
| Guardia Forest, Dimensional Vortex | 0x274 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Site 16, Dimensional Vortex | 0x275 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Sunken Desert, Dimensional Vortex | 0x276 | **Complete** (without lights; checked at several positions, not every screen) |
| Fiendlord's Keep, Dimensional Vortex | 0x277, 0x281 | **Complete** (0x277 is outdoors, without lights; checked at several positions, not every screen) |
| Tyranno Lair, Dimensional Vortex | 0x278 | **Complete** (checked at several positions, not every screen) |
| Ocean Palace, Dimensional Vortex | 0x279 | **Complete** (without lights to tag; checked at several positions, not every screen) |
| Truce Canyon, Dimensional Vortex | 0x27A | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Prison Towers, Dimensional Vortex | 0x27B | **Complete** (checked at several positions, not every screen) |
| Abandoned Sewers, Dimensional Vortex | 0x27C | **Complete** (checked at several positions, not every screen) |
| Geno Dome, Dimensional Vortex | 0x27D, 0x293-0x294 | **Complete** (0x27D seen in pictures only; its lamps and 0x293's need the live test; checked at several positions, not every screen) |
| Black Omen, Dimensional Vortex | 0x27E | **Complete** (checked at several positions, not every screen) |
| Forest Maze, Dimensional Vortex | 0x27F | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Mudbeast Den, Dimensional Vortex | 0x280 | **Complete** (without lights; checked at several positions, not every screen) |
| Heckran Cave, Dimensional Vortex | 0x282 | **Complete** (checked at several positions, not every screen) |
| Arris Dome Substructure, Dimensional Vortex | 0x283 | **Complete** (without lights; checked at several positions, not every screen) |
| Denadoro Mountains, Dimensional Vortex | 0x284 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Castle Dreamscape, Dimensional Vortex | 0x285 | **Complete** (seen whole from one view) |
| Leene Square Dreamscape, Dimensional Vortex | 0x286 | **Complete** (outdoors, without lights; seen whole from one view) |
| Household Dreamscape, Dimensional Vortex | 0x287 | **Complete** (seen whole from one view) |
| Winding Passage, Dimensional Vortex | 0x288 | **Complete** (lime torches; checked at several positions, not every screen) |
| Mount Emerald, Dimensional Vortex | 0x289 | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Millennia Wood, Dimensional Vortex | 0x28A | **Complete** (outdoors, without lights; checked at several positions, not every screen) |
| Time's Eclipse | 0x24F-0x252 | **Complete** (without lights to tag; the gates, the backdrop and the Dream Devourer are for the effects pass; the fight not seen) |
| Arena of the Ages | 0x29B | **Complete** (checked at three positions, not every screen) |
| Leene Square, scripted scenes | 0x050-0x051, 0x055, 0x0FC, 0x10E, 0x18E | **Complete** (only 0x051 has lights to tag; the Telepods and gate of 0x055 are for the effects pass) |
| Death Peak, scripted scenes | 0x056, 0x1AD | **Complete** (without lights to tag; 0x1AD seen in pictures only) |
| Manolia Cathedral, scripted scene | 0x057 | **Complete** (without lights) |
| Guardia Forest, scripted scene | 0x0CC | **Complete** (outdoors, without lights; seen in pictures only) |
| Lucca's house, scripted scene | 0x159 | **Complete** |
| Crono's house, scripted scene | 0x18F | **Complete** |
| "? ? ?" | 0x1DA | **Complete** (without lights; one position checked) |

### What comes next, in this order

The static tagging, the effects pass (Section 7B) and the PS5 test are done. The unnamed and unused rooms stay untouched.

**Still open:**

- The sanctum of Fiendlord's Keep (0x0AC) during the Magus fight: do its candelabra show, and should they then give light?
- **The upper half of the feast's bonfire (0x118) has no tile in the captures** (cause not found; a few patches of the ground and other sprites
  there have none either). It cannot be tagged, so only the lower half of the flame gives light. No seam shows in the PC pictures.
- **Blue and white blobs below the room in 0x133** (renderer, not tags; not fixed). The room ends above the bottom of the taller picture, and
  a moving layer, probably the time gate's, shows in the strip below it, with bloom. Seen with and without the lights.
- The lamps beside the moving belts of 0x07E, 0x27D and 0x293 on the console, and `perf:` figures for 0x051, lava rooms and an HD pack.
- Queen Zeal's and most other boss fights, the Telepods' scripted flash, and spells other than those listed in Section 7B: not seen on the PC.
- **Torches go dark while a text box is open at the top** (renderer, not tags). **Fixed for the zoomed-out view in `v0.5.4`** (Section 7B); as it was in `v0.5.3`: The lighting mask marks the box's
  rows, 30-93 of the picture's 248, as interface, but the room shown there still has its torches, just below the box as
  drawn. Those give no light until the box closes. Seen at `15 25 9` and `78 25 9`, where the guards stop Crono, and in 0x0F9 and 0x0FA. Likely
  place: `ui_px` and `mask_box_bgs` in `video.c` (`ps5/patches/egg-of-time.patch`).

---

## 7B. The `v0.5.4` Effects Pass

**Status 2026-12-31: released, and approved on a PS5.** The parts below stand in the order they were made; "checked on the PC" there is what was known at that step.

### Final live PS5 test (`416319b`, from the Windows Builder Kit)
- **Build:** `eboot.bin` 68,490,682 bytes; `1009 tiles, 1246 tags, 69 kinds`, no line left out.
- **Approved on the TV** in Subtle and Rich, with xBRZ 4x and with an EggHD Studio `hd_pack.bin` (Mods: On): window and ray contrast, the bulbs of 0x051, independent flames, the step 3 world effects, the fog's black sides, the step 4 reactive light, and the step 5 ripples and shimmer.
- **Headroom,** from the two measured builds before the ripples (tables below): `upload`, `lights` and `draw` together leave about 5 ms or more of a 16.7 ms frame at the 60 fps setting. `lines` runs beside them on its own thread, 8.2-11.0 ms on average.
- **No figures noted** for this last build, for an HD pack, for lava rooms, or for 0x051 with 64 lights.

### Tuning: windows, sun rays, 0x051
The live PS5 test of `v0.5.3` confirmed the light map; windows and rays washed the rooms out. The new values were tried on the TV as an override file in Subtle, approved, and are now in `lights_def.py`, `ps5/lights.txt` and `ps5_lightmap.c` (`sunwindow` is a built-in kind). `solid`, `skew`, `reach`, colours and all tile lines are as in `v0.5.3`: still `1,011` tags, `793` tiles, `59` kinds, no line left out.

| Kind | `glow` | `pool` | `radius` | `dim` | `haze` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `sunwindow` | 0.15 → 0.06 | 2.4 → 1.0 | 140 → 110 | 0.35 → 0.45 | 0.60 → 0.18 |
| `duskslit` | 0.15 → 0.08 | 1.2 → 0.8 | 80 → 70 | 0.35 → 0.45 | 0.22 → 0.12 |
| `breach` | 0.15 → 0.08 | 1.3 → 0.8 | 68 → 60 | 0.35 → 0.45 | 0.28 → 0.12 |
| `stainedglass` | 0.15 → 0.08 | 1.2 → 0.7 | 120 → 100 | 0.35 → 0.45 | 0.20 → 0.08 |
| `shrinewindow` | 0.15 → 0.08 | 1.4 → 0.8 | 110 → 95 | 0.35 → 0.45 | 0.25 → 0.10 |
| `nave` | 0.15 → 0.06 | 1.2 → 0.7 | 100 → 90 | 0.35 → 0.45 | 0.20 → 0.08 |
| `clawwindow` | 0.15 → 0.08 | 1.2 → 0.7 | 90 → 80 | 0.20 → 0.30 | 0.16 → 0.07 |
| `zealwindow` | 0.15 → 0.06 | 1.2 → 0.6 | 90 → 75 | 0.15 → 0.30 | 0.12 → 0.05 |
| `dreamwindow` | 0.15 → 0.08 | 1.6 → 0.9 | 110 → 95 | 0.35 → 0.45 | 0.30 → 0.12 |
| `festoon` | 1.3 → 0.5 | 0.02 → 0 | 24 → 4 | 0 → 0.20 | 0 |

- `litwindow` has no tiles and `towerlight` is a small outdoor light: both unchanged.
- `festoon` with `pool=0` casts nothing, so which 64 bulbs are tracked no longer matters.
- Not reachable from `lights.txt`: the shafts the game itself paints as additive layers (Fiona's Shrine, Manolia Cathedral) bloom by the renderer's own rule.
- **Delete `/data/eggoftime/mods/lights/lights.txt` on the console** once this build is on it.

### Logging and frame times
- **`lights:` lines** now go through `rt_log()`, to klog and `eggoftime.log`. Before, `say()` sent them to klog only.
- **`perf:` line**, every 10 seconds, in both logs. `EGG_PERF_LOG=<seconds>` in `/data/eggoftime/env.txt` changes that; `0` turns it off.
  `perf: loc 0x1b2, 59.9 fps, 0 late | ms avg/max: frame .., lines .., upload .., lights .. (3), draw .., present ..` (layout only, not a measurement)

| Part | What it times |
| :--- | :--- |
| `loc`, `fps`, `late` | The room at the end of the 10 seconds; frames shown; those shown more than 25 ms after the one before (loading counts too) |
| `frame` | From one shown frame to the next |
| `lines` | The game's lines drawn (`video_render_line`), on the game's own thread, beside the rest |
| `upload` | The pictures handed to the GPU, xBRZ 4x and HD art included |
| `lights` | `lm_build_atlas()` and its upload; in brackets the most lights at once |
| `draw` | The drawing calls and the HD-2D passes recorded |
| `present` | `SDL_RenderPresent`: the wait for the GPU and the screen. The GPU has no time of its own here |

- Wall time, so waits for worker threads count. The room for new CPU effects is what `upload + lights + draw` leave of 16.7 ms. PC numbers say nothing here: its GPU is emulated.

### Text box over torches (#58): fixed when zoomed out
On the box's lines the room is drawn again into `under[]`, without tile sources, so no tag could match. `under_hd` now keeps them, for the light map only; the picture itself is unchanged (`EGG_RENDER_CHECK`: 0 lines differ, with the box open at `15 25 9`). At 100% zoom the room beside the box is still marked as interface and stays dark: not touched.

### Lights in their own time
- **Bloom** was worked out once for each kind, so all its flames pulsed together. Each texel now takes the brightness of the light it belongs to, the same as that light casts. Lights past the 64th share one time.
- **Waves** in place of three added sines, which repeat: `flame` (slow swells, quick licks, now and then a short sinking), `pulse` (a long, uneven breath; `magic` and its copies), `hum` (a fine shiver, now and then a dip; `neon` and its copies). `wave=` in `lights.txt` chooses another. `flicker` and `speed` mean what they did, and each light runs up to 10% faster or slower.
- **As bright and as lively as before on average:** `flame` mean 1.000, spread 0.068 (was 0.070), range 0.81-1.16 (was 0.84-1.16).
- **In the game (0x1B2, 34 pictures):** the halos of the two braziers went from a correlation of 0.94 to -0.14.
- Kinds with `flicker=0` (lamps, candles, lanterns, windows, bulbs) stay steady, as before.
- **No shader changed**, so the SPIR-V is that of `v0.5.3`: the brightness reaches the shaders through the atlas.

### The fog of the 2300 AD domes: no bottleneck found
Read only, no code changed. In Bangor Dome, Arris Dome and, for comparison, Truce's inn without fog, with HD-2D and xBRZ off on the PC, the lines took 10.3, 10.2 and 10.5 ms a frame, and the game drew all its 60 frames. Blending the fog costs a little more in Arris (about 14% more line time by the renderer's profile). The `perf:` line will tell for the console.
The stepping is the game's own: the fog moves a whole DS pixel every 8 frames (by the source's own notes, for Arris Dome). The upstream game already glides it between pixels, but only with **Framerate** above 60 (`ws_field_fog`, `camera_smoothing()`). Seen on the PS5 at 90/120.

**Why Framerate above 60 changes the fog, the sides and the size** (read, and reproduced on the PC at the console's picture sizes; no code changed). One switch does all three, `camera_smoothing()` in `runtime/display.c`:

| Seen in 0x0E2 above 60 | Cause |
| :--- | :--- |
| `menu layer` 441x248 → 427x240 | Smoothing keeps 4 rows above and below (`VIDEO_SLIDE_ROWS`) and 8 columns at each side as a hidden margin to slide into. `VIDEO_ROWS_MAX` is 248, so 240 rows are left to show, and 427 columns at 16:9 |
| Fog glides | The fog (BG0) becomes a layer of its own (`ws_field_fog`), drawn between whole pixels |
| Black sides | A side effect: BG0 no longer counts among the shown layers, `repeat_bgs` drops to 0, and what lies beyond the room is cut to black |

- **Smooth fog and black sides at 60 with 441x248: possible.** A prototype outside the repository turns on the fog layer alone, without the margin (about three small edits in `video.c` and `display.c`). It kept 441x248 and the black sides, and the fog took the same 1/8-pixel steps as at 120.
- **The risk is upload time:** one more layer goes to the GPU each frame. On the PC `upload` rose by about 6 ms (27.3-27.4 against 20.7-22.5; its GPU is emulated, so only a hint). On the PS5 it was 10.53-12.69 ms at 90/120 against 6.40-9.24 at 60. Needs a PS5 test before it ships.
- **Done: black sides alone.** At 60 the fog no longer goes past the room: the frame start in `video.c` takes BG0 out of `repeat_bgs` **and** `wide_bgs` while `ws_field_fog()` knows it as fog. `wide_bgs` matters as much: it marked the fog as a layer of its own, which the cut at the room's ends leaves alone. No layer or upload is added, and the fog keeps its whole-pixel steps.
- **It holds** as long as BG0 stays blended on the same map in the same room. Asked anew each frame it failed twice: when a battle starts, the game stops the counter while the fog drifts on, and a late frame misses a step.
- **Checked on the PC at 60:** 0x0E2 (1,500 frames, through the start of its battle) and 0x0D1 (840), no frame with fog beside the room, the sides 0, 0, 0. Framing as before, 441x248. `EGG_RENDER_CHECK`: no line differs in 0x0E2, where 14,880 of 23,400 did before (the reference renderer never knew upstream's fix for the repeated fog). 0x0D1 still shows 5,280, all on the bottom screen's map panel, and so does the unchanged game, also in rooms without fog.
- **Battles:** at 60 the sides stay black from the walk into the fight. Above 60 the fog still comes to the sides when a fight starts: not touched.
- **Known gap:** a save state or resume made in the middle of a fight, loaded afresh, shows fog at the sides until the fight ends, as the fog has not been seen drifting yet.
- **Not one screen wide, not changed:** 0x0D2 fills the view with its own room, and its fog is drawn as before.
- **The smooth fog layer at 60** is not applied; it still needs a PS5 test of its upload time.

### Live PS5 test of `7d116ee` (Subtle, 60 fps)
`793 tiles, 1011 tags, 59 kinds`, no line left out. Milliseconds, average over each `perf:` line (largest single frame in brackets):

| Rooms | fps | `lines` | `upload` | `lights` |
| :--- | :--- | :--- | :--- | :--- |
| 0x1D0 (2-18 lights) | 59.8-60.2 | 8.43-9.80 (12.10) | 6.54-7.36 | 0.88-1.12 (1.56) |
| 0x024, 0x1F0, 0x030 (0-10 lights) | 59.8-60.2 | 8.43-9.91 | 6.18-10.33 | 0.44-1.15 (1.66) |
| 0x0E3, 0x0E2 at 60 | 60.0-60.4 | 8.22-10.64 (13.67) | 6.40-9.24 (13.69) | 0.59-0.92 (1.40) |
| 0x0E3, 0x0E2 at 90/120 | 66.6-72.3 | 10.37-11.05 | 10.53-12.69 | 0.77-0.94 (1.76) |

60 fps stays the target. `lines` and `upload` run side by side on different threads. Not visited: 0x051, or any room with 64 lights.

### Step 3: save points, gates, teleporters, arcs
`lights.txt` now has **1,141 tags on 904 tiles, 68 kinds** (75,313 B); the game leaves no line out. Only added lines: none of the 1,011 older tags changed. No code or shader changed.

| Kind | What | Rooms |
| :--- | :--- | :--- |
| `savepoint` | The save point's sparkle, soft green | All 47 save rooms captured; its 4 tiles are nowhere else |
| `timegate` | The blue spark of a closed gate | 0x053, 0x0E3, 0x110, 0x133, 0x15F, 0x1DA, 0x24F, 0x250; parts in 0x060 |
| `gateopen` | The whole disc of an open gate, from opening to closing | 0x055, 0x071 |
| `gateoff` | No light: gate tiles that also show as the blobs below 0x133 | three rim tiles everywhere, one tile in 0x133 only |
| `runepad` | The red teleporters, pulsing on the Skyway, still on the Land Bridge | 0x150, 0x151, 0x160-0x162, 0x164 |
| `telepod` | The Telepods' basins, blue to purple | 0x008, 0x055 |
| `omenpad` | The glowing disc under the Black Omen's beams | 0x061, 0x062 |
| `sunfoot` | The foot of the shaft of light: a faint warm pool | 0x185, 0x28D, 0x28E |
| `elecarc` | The electric arcs, quick and uneven | 0x26F; the same tiles in 0x060 and 0x250 |

- **Checked on the PC** in 14 rooms, before and after, Subtle, xBRZ 4x, 1080p. Voids beside the room: unchanged, or at most 3 of 255 brighter (the Arena's edge, 0x29B). The nearly black forest floor right beside the gate in 0x1DA rises by up to 10; that is ground, not void.
- **Seen but not asked for, and untagged:** the globe in 0x194 (its tiles are only there), the violet sparkle on the bucket at the End of Time (0x1D0), the Skyway's domes on the world map (0x1F4).

### What tags cannot do (the list for step 4)
| Effect | Why |
| :--- | :--- |
| Mammon Machine, Queen Zeal, Lavos, Dream Devourer | No usable tile source, or drawn by blending whole layers. Step 4 below |
| Battle and spell effects | Short, often scaled or additive: need the reactive way |
| Telepods' flash | Scripted; not seen in the captures. The warp swirl in 0x055 has a tag |
| Open gate while it grows and shrinks | Mostly tiles, and lit now; about 1% of its texels in 0x071 had no tile, probably scaled |
| Purple triangle glow in 0x060 | A small additive BG0 shape; lit since step 4 |
| Body of the shaft of light (0x185, 0x28D, 0x28E) | Has tiles, but shares them with the Mammon Machine's beam in 0x14B; left alone on purpose |
| Column of the Black Omen's beams | Has tiles, but shares them with the capsules in 0x1C3; left alone on purpose |

### Step 4: reactive light (approach B)
Effects that no tile tag can name now light the floor, walls and fighters around them, in their own colours. No shader and no tag changed.

**How it works**
1. `dp_ps5_update_era()` tells the light map each frame whether a fight is on (overlays 0 and 3 resident). `lm_react()` turns that and the room into flags, asked once a frame, in the field scene only.
2. The mixer in `video.c` marks effect pixels in the mask's red byte: `LM_EFFECT` (254, blooms like 255) or `LM_EFFECT_PLAIN` (253, looks as the room does, no bloom).
3. `lm_build_atlas()` adds those pixels up in a grid of 63x31 cells (8x8 pixels each), blurs it near and wide, smooths it over time (quick to flare, slower to go) and adds it to the same `pool` and `haze` the tagged lights use. It is apart from the 64-light cap, and its cost does not grow with the number of effects.

**What counts as an effect**

| Where | Pixels |
| :--- | :--- |
| Any fight | Glowing or additive sprites; BGs on a 512x512 map, blended or bright; the backdrop coloured through a window (Fire II's ring) |
| Listed rooms (`react_rooms[]` in `ps5_lightmap.c`) | Whatever the DS adds light for: 0x008, 0x055, 0x060, 0x14B, 0x19F, 0x1A6, 0x1A7, 0x1D3, 0x1DB, 0x1DF, 0x250. In 0x250 also the solid BG2 and BG3 |

In the rooms looked at, a room's own BGs sit on 512x256 maps, so sun shafts and fog do not count, not even in a fight.

**Guards**
- Text boxes and menus are marked as interface before any of this.
- The light fades out as effects cover about 30% to 65% of the picture, sooner for white ones, and as the picture itself turns white. The Lavos rooms, 0x1A6 and 0x250 keep at least 35% despite the cover, since there the glow filling the picture is meant.
- Bright pixels take less light, and an effect's own pixels take little.

**Checked on the PC** (same frame drawn with and without the reactive light)

| Check | Result |
| :--- | :--- |
| Fire II and Ice II (each by two casters), Flare, Lightning II, Luminaire | Light around them, in Subtle; Fire II, Flare, Lightning II and Luminaire also in Rich |
| Frenzy's white flashes | Unchanged |
| 0x039, 0x081, 0x0E2, 0x015, with the fight flag forced on | No effect pixels found: shafts, fog and text box unchanged |
| 0x14B, 0x060, 0x250, 0x1A7, 0x1D3, 0x1DF | Lit; slight in the Lavos rooms, which are bright already |
| 0x1A6 (fight with the Mammon Machine) | Barely changes: the picture is bright already |
| `EGG_RENDER_CHECK`, four spells | 0 of 14,880 lines differ in each |
| Tags | 904 tiles, 1,141 tags, 68 kinds, none left out |

**Cost of `lm_build_atlas()` on the development PC**, synthetic full-size picture: 0.2 ms without effects, about 1.0-1.1 ms with them, however many there are. On the PS5 `lights` averaged 0.93-1.13 ms in 0x0E4 with a battle (next table). To measure a room, compare `lights` in the `perf:` line in and out of a fight.

**Not seen**
- The Telepods' scripted flash. 0x008 and 0x055 are listed for it, but nothing additive appeared there. The blue swirl in 0x055 is lit by its step 3 tag.
- 0x19F and 0x1DB show no additive pixels in the captures, so nothing changes there yet.
- Queen Zeal's fights, the other Black Omen fights and every other boss: the fight rule covers them, but none was played. 0x1C3 outside a fight stays as it was.
- Only the spells above were tried, all in 0x0E2.
- Lightning II's large solid wedges bloom while they are bright. Watch them in Rich.

**PS5 build:** `eboot.bin` 68,483,258 bytes, no warnings, no `gen/` dependency in `runtime/*.o`.

### Live PS5 test of `3f1ef42` (Subtle and Rich, 60 fps)
`904 tiles, 1141 tags, 68 kinds`, no line left out. Approved on the TV: the fog's black sides, the step 3 world effects and the step 4 reactive light. Milliseconds:

| Rooms | fps | Late frames | Steps |
| :--- | :--- | :--- | :--- |
| 0x0E7 (34 lights), 0x1F2 (32 lights) | 59.9-60.1 | 0 | `lights` 0.89 average (1.38 max) |
| 0x0E4 (16-19 lights, with a battle) | 59.8-60.0 | 0 in play | `lines` 8.75-11.00, `upload` 6.63-8.90, `lights` 0.93-1.13 (1.99 max), `draw` 0.08-0.12, `present` 0.07-0.08 |
| 0x0E2, 0x0E3, 0x1D0 | 59.8-60.0 | 0 in play | 1-4 late frames only when the HD-2D preset is switched |

### Step 5: ripples and shimmer (approach D)
Lava and water sway, open gates and the End of Time's pillars tremble, and the air above lava shimmers. Settings and limits: [LIGHTS.md](LIGHTS.md#ripples-and-shimmer-v054).

- **No new pass:** the strength travels in the alpha byte of the layer mask, which was unused. Time, strength and camera scroll use spare push constants of the final pass. Of the four shaders only `hd2d_composite` changed; `spirv-val` passes.
- **Tags:** `lights.txt` has **1,246 tags on 1,009 tiles, 69 kinds**; new are the kind `water` and its 105 lines. Of the older lines only `lava`, `portal`, `timegate` and `gateopen` changed (settings added).
- **Where:** lava in 0x262, 0x266, 0x267, 0x28F; the gate in 0x055 (0x071 has the same tag, but no gate was open there when captured); pillars in 0x054 and 0x1D0; water in 0x08E, 0x08F, 0x090, 0x1DA, 0x214, 0x218, 0x255, 0x284. Barely visible in 0x15F, 0x1D0 and 0x218.
- **Tyranno Lair:** no liquid lava in the captures looked at, only red rock, so nothing moves there.
- **Strength:** at most 1.1 native pixels (lava), 0.7 (water), times 0.80 in Subtle.

**Checked on the PC** (the same frame with and without ripples, Subtle; four of the rooms also in Rich)

| Check | Result |
| :--- | :--- |
| Rooms above | Only the surfaces change; sprites, shores and black do not. Exception: the heat over the lava slightly moves the ladder in 0x266 |
| Battle window and fighters over the falls in 0x08F | Still |
| 0x1B2 and 0x031, which must not change | 0.00%, at most 1 of 255 |
| Guard, brute force over synthetic pictures | No pixel reads across a border |

**Cost of `lm_build_atlas()` on the development PC**, synthetic full-size picture: 0.17 ms with nothing in view, 0.59 with water everywhere, 1.62 with lava everywhere (0.16 and 1.24 before for the first and last). On the PS5 compare `lights` in the `perf:` line in 0x266.

**Not tested with ripples on the PC:** a dialogue box over water or lava, an HD pack (approved on the PS5 since), a frame rate above 60, `EGG_RENDER_CHECK`.

### Findings for the effects pass
- **Tile sources** are recorded for unrotated tiled sprites only (`!affine` in `render_objs_cols`), so rotated or scaled sprites and the 3D layer cannot be tagged.
- **CPU cost of `lm_build_atlas()` on the development PC**, a synthetic full-size picture: 0.13 ms without lights, 1.1 ms with 16 flames, 3.5 ms with 64. No dearer than before (0.14, 1.4 and 4.0 ms, measured another way). The `perf:` line gives the PS5's.
- **The game in `build/pc-capture/`** still has the `v0.5.3` `video.c` and `display.c`: `rebuild.sh` takes over `ps5_lightmap.c`, but neither the text box fix nor the `perf:` line. The checks above used a copy outside it.

### Build paths out of the kits (#57)
- **Own objects:** every compiler call maps the source folders to `/build/...`. Compared with the build before, all loaded sections of the 71 runtime objects, SDL3, `libps5_platform.a` and `libxbrz.a` are byte for byte the same; in FFmpeg only path strings differ.
- **RADV is not rebuilt:** its 2,080 paths stand in debug sections only. The packagers overwrite the home folder with `/build////...` of the same length in the staged copy, so the driver's code is the one tested on the console. `PROVENANCE.txt` in the kit gives both checksums.
- **The guard** reads every file and file name, also inside ZIPs and compressed debug sections and as UTF-16, for the user name, the workspace and any home folder. Allowed are only the public build machines' `runner` and PuTTY's author in the SDK's `plink.exe`. Tried on planted leaks of each sort: all refused. The `v0.5.3` stages are refused too.

### `v0.5.4` Builder Kits, as published

| | Windows | Linux |
| :--- | :--- | :--- |
| ZIP | 165,661,745 bytes, 3,461 files | 108,620,676 bytes, 3,299 files |
| SHA-256 | `2577e782ffec735fb30f42c74686173a8f72050974cdf03f7bf5db5b53efb655` | `4f95be351c2666aeb5b8aaa3d68ebb5dd350d78817ac9f50c741e1899613fe07` |
| Unpacked, ROM added, built | In a folder with spaces, by `build.cmd` | In `/tmp`, by `build.sh` |

- **Packed again for the release,** as `LIGHTS.md` is in both kits and changed after the PS5 test. By name, size and checksum, every other file is the same as in the tested kits (Windows `abce1ef8...`, Linux `3cb3a407...`), and the Windows kit builds byte for byte the `eboot.bin` tested on the PS5 (`6586fda4...`).
- **Both results:** `eboot.bin` 68,490,682 bytes, the same size as the development build; the checksums differ, so this is parity of size, not of content. `self --inspect`: signed, integrity valid. `lights.txt` the same as in the repository, 1,246 tile lines.
- **Paths:** none in either unpacked kit, and none in the title folders they build.
- **The same files** in each kit as in `v0.5.3`, none added or gone.
- **Patches:** `egg-of-time.patch` 159,790 B, 30 files, `+1,673 / -121`, in sync with the working tree and reverse-applies; `sdl.patch` unchanged.

---

## 8. Copy-Paste Master Save-State Block (Paste as Message #1 in Any Future Chat)

```markdown
=== PS5_EggOfTime MASTER SAVE STATE — v0.5.4 (2026-12-31) ===
Repo:       https://github.com/saltentrepreneur8534/PS5_EggOfTime (PRIVATE, branch: main, release commit: 1ee93c8, tag: v0.5.4 (tag object 7b1b3fb), 78 tracked files; documentation commits follow it)
Release:    https://github.com/saltentrepreneur8534/PS5_EggOfTime/releases/tag/v0.5.4
Title:      v0.5.4: HD-2D Effects Pass
Title ID:   PPSA99395 | Content ID: UP9000-PPSA99395_00-EGGOFTIME0000000 | flexibleMemorySize: 1073741824 (1 GiB)
Git Author: SaltEntrepreneur8534 <SaltEntrepreneur8534@users.noreply.github.com>

HOST & TARGET STACK:
- Host: Windows 11 + WSL2 Ubuntu 24.04, workspace `~/ps5-recomp/`.
- Shell helper: `cliprun` in `~/.bashrc`. Keep pasted scripts 7-bit ASCII (emit UTF-8 via Python `\uXXXX`), never nest triple backticks inside fenced bash blocks, use `GIT_PAGER=cat`, append `</dev/null` on Windows `.exe` calls, and pass `X.Y.Z` without leading `v` to `package-*-kit.sh`.
- Shader toolchain (dev only; zero Builder Kit dep): `glslc`, `spirv-opt`, `spirv-val`; rebuild with `ps5/tools/build-shaders.sh`.
- Target PS5: Launch Disc Edition, FW 13.42, Y2JB + kstuff/kstuff-lite + elfldr 0.28 + ShadowMountPlus + PS5Upload (File Explorer only).
- Storage split: `/data/homebrew/PPSA99395/` -> `/app0/` (RO: title, ROM, shipped `lights.txt`); `/data/eggoftime/` (RW: saves, states, resume, `local_achievements.ini`, settings, mods, steam, `eggoftime.log`, `crash.log`).

TOOLCHAIN & PATCHES (`~/ps5-recomp/`):
- `PS5_Vulkan` (`7f492b4`), Payload SDK (`b83202be`), Mesa 26.2.0 RADV (`1ba9874f478`), `libc.prx` (`1,284,674 B`), SDL3 `3.4.10`, FFmpeg `8.1.4` (`EGG_MEDIA=ON`, 6 threads), xBRZ `1.9` (4-thread pool), `.deps/win-tools/` (static `ps5-native-tool.exe`, `dsd.exe 0.12.1` + `vcruntime140.dll`, Python `3.13.13`, UCRT `llvm-mingw 18.1.8`), 12 licenses in `licenses/`.
- `ps5/patches/egg-of-time.patch`: `159,790 B`, 30 files, `+1,673 / -121`, against `power-pudu/egg-of-time` `fa13b7b` (`v1.9.0`, branch `ps5-port`), in sync with the working tree.
- `ps5/patches/sdl.patch`: `11,882 B`, 10 files, `+167 / -0` (unchanged since v0.5.2).

FEATURES SO FAR:
- v0.1.0-v0.4.4: static recompilation, `/app0/` vs `/data/eggoftime/` split, xBRZ 4x, FFmpeg cutscenes and custom audio, 32 offline trophies + chimes, `crash.log`, zero-install Windows kit + Linux kit.
- v0.5.0-v0.5.1: `EGGHD01` `hd_pack.bin` streamer (128 MiB Clock-LRU), Dual-Index Live-Palette, Dual-Layer HD Alpha-Blending, curated 4K defaults (`cfgver = 2`), `Auto` filter, `OLED` profile.
- v0.5.2: 6-pass RADV HD-2D Lite post-processor (bloom, relief, tilt-shift, era grade; `Off`/`Subtle`/`Rich`/`Custom`), opaque-tile pinhole seal.
- v0.5.3: full-game HD-2D light map (`1,011` tags, `793` tiles, `59` kinds); all `136` listed areas complete (Present, Middle Ages, Future, Prehistory, Antiquity, End of Time, Black Omen, Lost Sanctum, Dimensional Vortex, Time's Eclipse, Arena of the Ages, scripted scenes). Code: `ps5/src/ps5_lightmap.{h,c}`. Override: `/data/eggoftime/mods/lights/lights.txt`, live in ~2 s with Light tools on.
- v0.5.4: effects pass. `ps5/lights.txt`: `82,111 B`, `1,481` lines, `1,246` tags, `1,009` tiles, `69` kinds. World effects (save points, gates, teleporters, arcs), reactive battle/boss light, lava/water/gate ripples and shimmer, independent flame waves (`wave=`), toned-down windows and rays, 2300 AD fog kept in its room at 60 fps, torches lit below text boxes when zoomed out, `lights:` and `perf:` lines in `eggoftime.log`, build paths stripped from the kits with a leak guard (`kit-paths.py`).
- Light map limits: max 8 rooms per `loc=` line; `radius` 4-300 even on kinds that give no light; `pool` > 0 and `radius` wider than the bloom beside black (exceptions: `thruster`, `festoon` in 0x051); 64 cast lights at once; `grow()` lights big areas from their bounding box; keep the `RECOLOR` and `SKIP` guards in `tag.py`; never run `elc.py` (26 GB RAM), use `crop.py`/`chk.py`/`last.py`.
- Companion tool: **EggHD Studio** `v0.2.1` (`72e9fa4`, private repo), compatible with `EGGHD01` v2 packs.

VERIFIED v0.5.4 ARTIFACTS:
- Windows Builder Kit: `PS5_EggOfTime-BuilderKit-Windows-v0.5.4.zip` (`158.0 MiB` / `165,661,745 B`), SHA-256 `2577e782ffec735fb30f42c74686173a8f72050974cdf03f7bf5db5b53efb655`.
- Linux Builder Kit: `PS5_EggOfTime-BuilderKit-Linux-v0.5.4.zip` (`103.6 MiB` / `108,620,676 B`), SHA-256 `4f95be351c2666aeb5b8aaa3d68ebb5dd350d78817ac9f50c741e1899613fe07`.
- Clean-room `eboot.bin` (`68,490,682 B` on both): Windows `6586fda45aa5ac488422b2b4bb39267c70ce807949586e695d0ab40ad0608308` (`140.7s`, native, path with spaces); Linux `97de7dda052c41a70ca15f72d9e37e564f4e9b19d5179f3df0366bf058254388` (`141s`, isolated `/tmp`).
- Local dev `dist/PPSA99395/eboot.bin`: `68,490,682 B`, SHA-256 `01ea91cb0b65284b86db67752322c866c246a4b16a1fb6f0a5eb021fc1c814dc`.
- Live PS5 test PASSED (Subtle and Rich; `xBRZ 4x` and `hd_pack.bin`). The published kits differ from the tested ones only in `LIGHTS.md`.

RULES:
- Clean room: never commit `CT.nds`, extracted ROM data, generated C (`gen/`), `eboot.bin`, room captures or pictures from them, saves, `hd_pack.bin` or `.ttf` fonts, and never put them in a Builder Kit.
- Do not modify the published v0.5.3 and v0.5.4 tags or their archives.
- `ps5/lights.txt` is written whole by `tag.py`: make lasting changes in `lights_def.py`, or the next run loses them.
- `build/pc-capture/` (git-ignored, exists ONLY on the dev PC; ~21 GB of captures, ~37 GiB in all): generator `lights_def.py` + `tag.py`, PC game, captures. NEVER wipe it, never `git clean -x`.
- Full references: `docs/MASTER_REFERENCE.md` and `docs/LIGHTS.md` on `main`.

NOT MEASURED: `perf:` figures for the final build, an HD pack, lava rooms, and 0x051 with 64 lights.
CONTINUE FROM HERE:
1. Read `perf:` lines on the console in 0x051, 0x266 and with `hd_pack.bin`; look at the belt lamps in 0x07E / 0x27D / 0x293.
2. Open points: "What comes next" in Section 7A.
3. Graphics overhaul with EggHD Studio.
=== END SAVE STATE ===
```
