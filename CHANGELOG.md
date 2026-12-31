# Changelog

All notable changes to **PS5_EggOfTime** (`PPSA99395`) are documented in this file.

## [v0.5.4] — 2026-12-31 — HD-2D Effects Pass

`lights.txt` now holds `1,246` tags on `1,009` tiles, in `69` kinds (`1,011`, `793` and `59` in `v0.5.3`).

### HD-2D light map
- **Windows, sun rays and the bulbs of Leene Square by night** toned down after the first test on a PS5: less haze and bloom, more contrast.
- **Every flame, lamp and orb flickers in its own time.** Lights of one kind no longer bloom in step, and the flicker no longer repeats: `flame`, `pulse` and `hum`, chosen with the new `wave=` setting in `lights.txt`.
- **Save points, time gates, teleporters and electric arcs give light:** save points' sparkles, closed and open gates, the red teleporters of the Skyway and Land Bridge, Leene Square's Telepods, the Black Omen's beam pads, the foot of the shaft of light in the Small Cave, and the arcs of the Temporal Research Lab. 130 new tags.
- **Reactive light:** spells, battle effects and bosses light the floor, walls and fighters around them in their own colours, as do the effects of eleven listed rooms, among them the Mammon Machine's and Lavos'. It needs no tags, takes none of the 64 lights, and fades out as an effect fills or whitens the picture.
- **Ripples and shimmer:** lava and water sway, open gates and the End of Time's pillars tremble, and the air above lava shimmers. Characters, text boxes, shores and black stay still. New settings `ripple=` and `shimmer=`, the kind `water` and its 105 tags.

### Fixed
- **2300 AD fog:** at 60 fps the domes' fog no longer spills onto the black sides beside the room. Above 60 fps it can still do so when a fight starts.
- **Torches stay lit below an open text box** at the top of the screen, when zoomed out. At 100% zoom they still go dark.

### Logging
- The light map's `lights:` lines now reach `eggoftime.log` too, not only klog.
- **`perf:` line** every 10 seconds: frame rate, late frames and milliseconds for each step of a frame. `EGG_PERF_LOG=<seconds>` in `env.txt` changes the interval, `0` turns it off.

### Builder Kits
- **Build paths removed:** the kits' compiled files no longer hold the build PC's folders or user name.
- **Leak guard:** `ps5/tools/kit-paths.py`, run by both packagers, refuses a kit that names a local path or user, also inside archives and compressed debug sections.

### Verification
- **Hardware:** passed on a PS5, built from the Windows Builder Kit, in `Subtle` and `Rich`, with `xBRZ 4x` and with an EggHD Studio `hd_pack.bin` (Mods: On). The log shows `1009 tiles, 1246 tags, 69 kinds` and no line left out.
- **Performance on the PS5** (`perf:` lines of two builds from before the ripples, with up to 34 lights and in a battle): 59.8 to 60.2 fps at the 60 fps setting. `upload`, `lights` and `draw` together leave about 5 ms or more of a 16.7 ms frame; `lights` averages up to 1.15 ms. No figures were noted for the final build, an HD pack, lava rooms, or Leene Square by night with its 64 lights.
- **The published kits** were packed again after that test. They differ from the tested ones only in `LIGHTS.md`; every other file is identical, and the Windows kit builds exactly the `eboot.bin` that was tested.
- **Windows Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Windows-v0.5.4.zip` (`158.0 MiB` / `165661745` bytes, `3461` entries)
- **Windows Builder Kit SHA-256:** `2577e782ffec735fb30f42c74686173a8f72050974cdf03f7bf5db5b53efb655`
- **Linux/WSL2 Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Linux-v0.5.4.zip` (`103.6 MiB` / `108620676` bytes, `3299` entries)
- **Linux/WSL2 Builder Kit SHA-256:** `4f95be351c2666aeb5b8aaa3d68ebb5dd350d78817ac9f50c741e1899613fe07`
- **Clean-Room Verification** (both builds run at the same time on one PC):
  - Native Windows `cmd.exe /d /c build.cmd` inside a folder path with spaces (zero WSL2): passed in `140.7s` (`eboot.bin` `68490682` bytes, SHA-256 `6586fda45aa5ac488422b2b4bb39267c70ce807949586e695d0ab40ad0608308`).
  - Isolated Linux `/tmp` extraction + `build.sh`: passed in `141s` (`eboot.bin` `68490682` bytes, SHA-256 `97de7dda052c41a70ca15f72d9e37e564f4e9b19d5179f3df0366bf058254388`; same size as Windows).
  - `PPSA99395/lights.txt` from both builds is byte for byte `ps5/lights.txt` (`82111` bytes, `1246` tags).
  - No local path or user name in either unpacked kit or in the title folders they build.

## [v0.5.3] — 2026-12-31 — Full-Game HD-2D Light Map

### HD-2D light map
- **Tagged lights (`ps5/src/ps5_lightmap.{h,c}`, `docs/LIGHTS.md`):** `lights.txt` names the texels of native tiles that give off light (flame, lamp, lit window, sun window, neon, magic, or your own kinds), by tile hash, so it works with xBRZ 4x and HD packs alike. `ps5/lights.txt` ships beside `eboot.bin`, from source builds and both Builder Kits; it covers Norstein Bekkler's tent, the houses of Truce, Guardia Castle (Present and Middle Ages) with its dungeon, Medina, the End of Time, Crono's and Lucca's houses, Melchior's Cabin, the Forest Ruins, Heckran Cave, Porre, Fiona's Shrine with the campfire scene, Choras, the Present's Sun Shrine, the Northern Ruins, and the Middle Ages' Truce, Manolia Cathedral, Dorino, Porre, Fiona's Villa, Frog's burrow, the Magic Cave, Fiendlord's Keep, Ozzie's Fort, Choras, Giant's Claw and the Sun Shrine, and the Future's domes, Derelict Factory, Abandoned Sewers, Geno Dome, Sun Temple and Sun Shrine, and Prehistory's Ioka, Reptite Lair, Tyranno Lair and Sun Shrine, and Antiquity's Enhasa, Kajar, Zeal Palace, Ocean Palace and Blackbird, and the Black Omen, and the Lost Sanctum's Primeval Fortress, Tower of the Ancients, Mount Emerald's cave and Winding Passage (Prehistory and Middle Ages), and the Dimensional Vortex' Ancient Keep, Curious Village, Volcano and Temporal Research Lab, its rooms that use earlier areas again, the Castle and Household Dreamscapes, and the Arena of the Ages, Leene Square by night and the houses' scripted scenes: 1011 tags. Other rooms look as they did, but for the fixes below.
- **Light that falls on the scene (`hd2d_composite.frag`):** tagged lights light the floor, walls and characters around them, flicker, darken the room between them, and turn the BG relief toward them; sun windows cast a slanted shaft.
- **Light in the air (`haze`):** flames and lamps have a halo and sun windows visible rays, kept inside the room. A flame's halo is tight and leaves black as black, so dark doorways and bars stay sharp. The built-in kinds light further and stronger, and sun windows no longer bloom over their own bars.
- **Light tools (System Settings → Picture):** `Show lights` shows what counts as light; `Capture rooms` saves rooms for `ps5/tools/light_tagger.html`, an offline page for tagging them.
- **Handoff (`docs/MASTER_REFERENCE.md`):** what is mapped, the PC capture workflow, and the ROM's room exit table (`K_NEW3.BIN`, 0xF386), which gives real entry coordinates for rooms reached from other rooms, and the order for the rest of the game, region by region: every named area is done, and the effects pass is next. It also records why a kind that blooms beside black needs a small `pool`, never 0. It also covers the limit of 8 rooms on a `lights.txt` tile line: the game leaves out a longer line whole, so long lists are split over several lines.
- **Guardia Castle and its dungeon:** torches, braziers, tall windows and kitchen lamps, and four light kinds set in `lights.txt`: `lantern`, `duskslit`, `breach` and `stainedglass`.
- **Medina:** lit by Truce's tags, as its houses share their tiles; checked, no new tags.
- **End of Time:** the portals and the lamp post, with two kinds of their own, `portal` and `lamppost`; the void around the platforms stays dark.
- **Crono's and Lucca's houses:** lit by Truce's tags; checked, no new tags. A flat End of Time portal tile, tagged for every room, is now tagged for the End of Time only.
- **Leene Square and Guardia Forest:** checked; in daylight and without lights, so no tags.
- **Forest Ruins:** the sealed pyramid casts a soft blue light, with a kind of its own, `barrier`, in that room only.
- **Zenan Bridge and Melchior's Cabin:** checked, no new tags; Truce's tags light the cabin.
- **Heckran Cave, Fiona's Shrine and the campfire in her forest:** the cave's torches, the shrine's tall windows (`shrinewindow`) and the campfire (`campfire`).
- **Porre:** lit by Truce's tags; checked, no new tags.
- **Choras, West Cape, the Sun Shrine and Fiona's Forest (Present):** checked, no new tags; Truce's tags light Choras and Heckran Cave's light the shrine's torches. West Cape and the forest have no lights.
- **Northern Ruins:** the blue torches and braziers cast blue light (`blueflame`). The torches were lit orange before, as they share tiles with warm ones.
- **Truce, Truce Canyon, Guardia Forest and Manolia Cathedral (Middle Ages):** windows, fireplaces (`hearth`), wall candles (`candle`), the cathedral's white windows (`nave`) and stained glass. The canyon and the forest have no lights.
- **Zenan Bridge, Dorino, the Denadoro Mountains, Porre and Fiona's Villa (Middle Ages):** checked, no new tags; Middle Ages Truce's tags light the houses. The bridge and the mountains have no lights. Cooking fires no longer pick up a trace of the fireplaces' light.
- **Cursed Woods:** the candle in Frog's burrow (`tablecandle`); the woods have no lights.
- **Sunken Desert and Magic Cave:** checked, no new tags; the desert has no lights, and Heckran Cave's tags light the cave's torches.
- **Fiendlord's Keep:** wall lamps (`keeplamp`), candelabra (`candelabra`), the towers' lights (`towerlight`), and the sanctum's blue flames (`fiendflame`) and statue flames (`idolflame`). The sanctum's void is now black, without the grey smudge around each flame. Its candelabra, painted black, are not tagged; the Magus fight was not checked, so they give no light if they show there.
- **Ozzie's Fort, Choras and the Sun Shrine (Middle Ages):** the Keep's candelabra now light the fort too; Middle Ages Truce's tags light Choras and Heckran Cave's the shrine's torches.
- **Giant's Claw:** the green torches and braziers cast green light (`greenflame`); the torches were lit orange before, as they share tiles with warm ones. Its tall windows have a soft, straight light (`clawwindow`) that leaves the pits black.
- **The Present and the Middle Ages are complete:** every named area of both eras is mapped or checked, but for the places new in the DS version, which come last.
- **Bangor, Trann, Arris (with its substructure), Proto and Keeper's Domes (Future):** the sealed doors' emblem (`sealemblem`) and lamps (`seallamp`) and the Enertrons' gauges (`enertron`) give light; idle consoles and monitors stay dark. The biggest substructure rooms were checked at several positions, not every screen, and the sealed doors were not seen open.
- **Derelict Factory and Abandoned Sewers (Future):** lasers (`laser`), lift pads (`liftpad`), indicator LEDs and floor lamps (`led`), tubes (`tubelamp`), warning lamps (`warnlamp`) and gate lamps (`gatelamp`) give light. Lasers and gate lamps take the texels' own colour. Lamps that are switched off, monitors and portholes stay dark. The big rooms were checked at several positions, not every screen, and the factory was not seen with its lasers off.
- **Geno Dome (Future):** built from the Factory's tiles; its orange lamps and gate lamps, with a pulsing red one, now give light too. Idle consoles, robots and floor domes stay dark. The big rooms were checked at several positions, not every screen. The lamps beside the moving belt (0x07E) hardly glow in the PC pictures and need a look on the console.
- **Sun Temple (Future):** the small flames in its columns (`columnflame`) give light. The boss fight was not seen.
- **Prehistory, first half:** Ioka's hut fires (`hutfire`), the feast's torches (`feasttorch`) and bonfire (`bonfire`), and Reptite Lair's torches. Mystic Mountains, Forest Maze, Hunting Range, Laruba Ruins and Dactyl Nest have no lights. Only the lower half of the bonfire's flame is tagged, as the captures have no tile for the upper half.
- **Prehistory complete:** Tyranno Lair's standing braziers (`lairflame`), and its windows no longer throw slanted shafts into the pits. Its ruins have no lights; the Sun Shrine was lit already.
- **Antiquity, Zeal and the sky:** the candelabra (`zealcandle`) and the bright curtained windows (`zealwindow`) of Enhasa, Kajar and Zeal Palace. The Skyway and Land Bridge have no lights; their teleporters and the Mammon Machine wait for the effects pass.
- **Antiquity, the ground:** Small Cave, Algetty, Terra Cave, Mudbeast Den, the Mountain of Woe, the Surviving Village, North Cape and the Sun Shrine: checked, no new tags. Ioka's tags light the village's hut fires and Heckran Cave's the shrine's torches; the rest have no lights. Small Cave's blue spark and shaft of light wait for the effects pass. The big rooms were checked at several positions, not every screen.
- **Antiquity, Ocean Palace:** the pulsing orbs over its doors (`palaceorb`) and the teal tubes in the Mammon Machine's hall (`halltube`) give light; the Sun Temple's tags already light its column flames. The Mammon Machine and Lavos wait for the effects pass. The south part of the hall was not captured. 692 tags in all.
- **Antiquity complete:** the Blackbird's engines (`thruster`), the teal lights in its floors (`conduit`) and the blinking arrows beside its conveyors (`beltsign`). The engines cast no light, so the sky stays clean, and the still vents in the ducts stay untagged. The big rooms were checked at several positions, not every screen. 703 tags in all.
- **Black Omen complete:** the pulsing green bands on its walls (`omenarc`), the orbs in its alcoves (`omenorb`), the glowing pipes in its shafts (`omenpipe`) and the capsules' bright bases (`halltube`) give light; the Sun Temple's and Ocean Palace's tags already light its column flames and door orbs. The voids beside the walkways stay dark. The circuit floors and the reliefs' orange caps stay untagged. The beam pads, Queen Zeal and Lavos wait for the effects pass; the fights were not seen, and the big rooms were checked at several positions, not every screen. 763 tags in all; next are the places new in the DS version.
- **Lost Sanctum, Prehistory side complete:** the lime torches of Winding Passage (`cavetorch`) give light in their own colour, no longer orange, and Primeval Fortress' braziers and tall windows are lit as the Tyranno Lair's; its wall torches were lit already. Mount Emerald, the Great Southern Swamp, Lightless Cave, the Village and Millennia Wood have no lights. The fights were not seen, and the big rooms were checked at several positions, not every screen. 795 tags in all.
- **Lost Sanctum complete:** on its Middle Ages side the candelabra in the Tower of the Ancients give light (`candelabra`); the tower's wall lamps and the torches of Winding Passage (orange here, not lime) and of Mount Emerald's cave were lit already. The Great Bridge, Southern Glade, Lightless Cave, the Village and Millennia Wood have no lights. One room, 0x28C, was seen in pictures only, not captured; the fights were not seen, and the big rooms were checked at several positions, not every screen. 799 tags in all; next is the Dimensional Vortex.
- **Dimensional Vortex, Batch 1 complete:** the Ancient Keep's blue torches cast blue light (`blueflame`, now 8 rooms, the most one line takes); they were lit orange before, as they share tiles with warm ones. Truce's tags already light the Curious Village's lamps. The Planar Interstice's circuit floors stay untagged, like the Black Omen's; Strath, Hallowed Falls, the Nameless Cave and the Frozen Cliffs have no lights. Only one view of the Planar Interstice was seen, the same from every position tried; the fights were not seen, and the big rooms were checked at several positions, not every screen. Still 799 tags; next is Batch 2: Volcano, Temporal Research Lab and Twilight Grotto.
- **Dimensional Vortex, Batch 2 complete:** the Volcano's lava (`lava`) and its moving fires (`lavaflame`) give light. The lava's light is gentle on purpose: the renderer lights a lake as one box around it, so a strong one would flood the rock beside it. The Temporal Research Lab's pads, LEDs and door panels were lit already by the Derelict Factory's tags; the Twilight Grotto has no lights. The electric arc in the Lab waits for the effects pass; the fights were not seen, and the big rooms were checked at several positions, not every screen. 845 tags in all; next is Batch 3: 28 rooms, the reused areas and three Dreamscapes.
- **Dimensional Vortex, the areas used again and the Dreamscapes:** the lights of the earlier areas now hold in these rooms too. The Winding Passage's torches cast lime light and the Black Omen's column flames green (`columngreen`); both were lit orange. The Castle and Household Dreamscapes have warm windows and lamps (`dreamwindow`, `dreamlamp`) that leave the dark around the rooms dark. The gate lamp in the Temporal Research Lab is lit. The Dimensional Vortex is complete.
- **Time's Eclipse, the Arena of the Ages and the scripted scenes:** Leene Square's strings of coloured bulbs glow by night (`festoon`), and Crono's and Lucca's houses in their scripted scenes have warm light that stays inside the room. The castle's tags light the Arena's torches. The rest has no lights. This completes the static lights for every named area.
- **Guide (`docs/LIGHTS.md`):** now explains the whole lighting system, its hard limits, how to tune or retag lights, the checklist for every edit, and what to look at in the PS5 test.
- **Death Peak and the Sun Shrine (Future):** checked, no new tags: the peak has no lights, and the shrine's torches were tagged already. The Future is complete, but for the places new in the DS version.
- **Site 16 and Site 32 (Future):** checked; outdoors and without lights, so no tags.
- **Known problem (PC capture build):** starting directly in the north end of Manolia Cathedral's hall (0x083, `83 22 6` or `83 22 25`) crashes with a call to address 0, so that end was not seen. Not looked into yet, nor tried on a console.
- **Known problem:** while a text box is open at the top of the screen, torches in the rows just below it (30-93 of 248) stop glowing until it closes.
- **Not yet done:** 60 fps frame pacing has not been tested on a console. Animated flame flicker and ripples, and battle and magic effects, come in a separate pass after the rooms are tagged.

### Fixed
- A tagged light behind a nearly opaque blended sprite no longer shines through it: the End of Time's portals lit the outline of a character standing before them.
- Fog, clouds and shadows no longer count as light and no longer flatten the relief of the room under them; additive layers and bright translucent sprites still glow.
- The party's part of the lighting mask no longer drifts up to 8 pixels off the characters while the camera glides.

### Developer
- `ps5/tools/build-shaders.sh` rebuilds `ps5_hd2d_spv.h` from `ps5/shaders`.
- `ps5/tools/build.sh` checks on every run that `lights.txt` in the title folder is the current one, and `ps5/tools/deploy.sh` always uploads it, as the upload skips files whose size has not changed.
- The Builder Kit scripts refuse to package a `lights.txt` without tags, room captures, or the light tagging tools of the development PC.

### Verification
- **Windows Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Windows-v0.5.3.zip` (`158.0 MiB` / `165631754` bytes, `3461` entries)
- **Windows Builder Kit SHA-256:** `51f923961470b2ea3b2f23ef4e9ef9cfe0f5b4dc85978dec9d52a22936a66db6`
- **Linux/WSL2 Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Linux-v0.5.3.zip` (`103.6 MiB` / `108590685` bytes, `3299` entries)
- **Linux/WSL2 Builder Kit SHA-256:** `25d4af7e1a61abed055e735a1f761c5c2c32597f24980fe01b331acd772db8e5`
- **Clean-Room Verification** (both builds run at the same time on one PC):
  - Native Windows `cmd.exe /d /c build.cmd` inside a folder path with spaces (zero WSL2): passed in `182.0s` (`eboot.bin` `68462522` bytes, SHA-256 `317eab6e017d20485e424b825ae4bdc694e1c347dce56843ffdfa4e9ff69da29`).
  - Isolated Linux `/tmp` extraction + `build.sh`: passed in `183s` (`eboot.bin` `68462522` bytes, SHA-256 `c595ec5618270ffa09f35baac3d58ad5900ce668971a5fb87cbe023e94f39c21`; same size as Windows).
  - `PPSA99395/lights.txt` from both builds is byte for byte `ps5/lights.txt` (`67444` bytes, `1011` tags).
  - Audit: all 71 prebuilt `runtime/*.o` objects free of `gen/` dependencies (`ninja -t deps`); zero ROM bytes, generated C files, `eboot.bin`, room captures or tagging tools in either archive.
- **Hardware Verification:** pending. The light map was developed and checked on a PC renderer; the console checklist is in `docs/LIGHTS.md`, section 4.

## [v0.5.2] — 2026-12-29 — Layer-Aware HD-2D Lite Lighting & Opaque Tile Pinhole Fix

### Layer-Aware HD-2D Lite Lighting (RADV Vulkan 6-Pass Post-Processor)
- **Zero-stall SDL3 Vulkan interop (`ps5/patches/sdl.patch`, `ps5/src/ps5_vk_interop.h`):** Added `SDL_PS5_VulkanBeginCustomPass` / `SDL_PS5_VulkanEndCustomPass` to record custom Vulkan passes directly inside SDL3's active frame command buffer without stalls or mid-frame vertex buffer resets.
- **6-pass RADV shader pipeline (`ps5/src/ps5_hd2d.{h,c}`, `ps5/shaders/hd2d_*.{vert,frag}`, `ps5/src/ps5_hd2d_spv.h`):** RGBA16F Dual Kawase emissive bloom chain (`W/4 → W/8 → W/16`), World BG-only procedural Sobel micro-normal relief, UV-normalized top/bottom field/overworld tilt-shift (auto-disabled in battles, warps, menus, and FMVs), OLED-safe highlight shoulder, and era split-tone color grading. All 4 SPIR-V shaders are pre-compiled and validated with `spirv-val --target-env vulkan1.0` (zero `glslc` dependency in Builder Kits).
- **Strict hardware layer masking (`runtime/video.{h,c}`):** Tags DS alpha-blended light layers, 3D effects, and brightness-effect emitters at full emissive priority, restricts opaque World BG bloom to pure all-channel peak white (sunlit windows), keeps all opaque party/NPC sprites unlit so characters never self-glow, and splits HUD/dialogue/minimap/System Settings/trophy popups cleanly after HD-2D compositing (`runtime/display.{h,c}`).
- **ROM-driven *Chrono Trigger* era grading (`runtime/discord_presence.{h,c}`, `runtime/sched.c`):** Reads Overlay 12's location-to-era table from ROM on VBlank, mapping End of Time (`area == 0x5c`) and Spekkio's room (`area == 0x5d`) to era `0x2C`.
- **Live Picture settings (`runtime/display.{h,c}`, `runtime/system_menu.c`):** Added **HD-2D Lighting** (`Off` / `Subtle` [default] / `Rich` / `Custom`) plus Custom sub-controls (**Emissive bloom**, **BG surface relief**, **Tilt-shift depth**, **Era color grade**) stored in `eggoftime.ini` with pure `[a-z]` keys compatible with `cfgver = 2`. Kept `Graphics filter = Auto` and the curated `v0.5.1` Picture menu layout intact.

### 4K HD Pack Pinhole Fix
- **Automatic opaque-tile sealing (`runtime/gfx_mod.{h,c}`, `runtime/display.c`):** Detects 100% opaque native 8×8 DS tiles (zero index-0 pixels) at `hd_pack.bin` load time (`GfxHdTile.opaque`) and falls back to the native pixel instead of `below` on any AI-upscaled transparent corner texel, eliminating repeating lower-layer pinhole leaks in solid black room borders (e.g., Medina House over portal backgrounds) across all existing packs without rebuilding them.

### Roadmap Note
- Future updates will focus on further refining the HD-2D lighting pipeline and overhauling all game graphics using **EggHD Studio**.

## [v0.5.1] — 2026-12-28

### Added
- **Dual-Layer HD Alpha-Blending (`runtime/video.h`, `runtime/video.c`, `runtime/display.c`):** Extended `VideoHd` with a second HD layer (`tile2`, `pal2`, `weight2`) and added per-texel dual-layer blending (`sample_hd_texel()`, `hd_mix2()`) in `compose_rows()`. Previously, translucent overlays (2300 AD dome fog in Proto/Arris/Trann/Keeper's Domes, Death Peak snow, End of Time transport pillars, water ripples) collapsed the underlying room into a single 1× BGR555 pixel; both the translucent overlay and the room/sprites underneath now render and blend at full 4× HD (and lower HD layers are promoted when only the bottom layer has HD art).
- **Curated 4K PS5 defaults & `Auto` graphics filter (`runtime/display.c`, `runtime/gfx_mod.h`, `runtime/gfx_mod.c`):** Locked `#ifdef EGG_PS5` defaults to **11× internal resolution**, **77% zoom out**, **16:9 aspect**, **Smaller** zoomed-out text, **60 fps**, **Off** frame skip, and **Graphics filter: `Auto`** (which dynamically resolves via `gfxmod_pack_active()` to **`Sharp`** when `hd_pack.bin` is active — avoiding both xBRZ double-filtering and `FILTER_PIXEL`'s integer letterboxing/nearest-neighbor shimmer — and falls back to **`xBRZ 4x`** when no HD pack is loaded). Added one-time `cfgver = 2` migration so existing `eggoftime.ini` files automatically adopt the new baseline while preserving future user changes.
- **Tuned `OLED` color profile (`runtime/display.c`):** Added **`OLED`** (`SET_COLOR = 4`) using a custom monotonic 256-entry LUT (true `0` black, lifted shadow toe to prevent dark-room crush in 600 AD / 2300 AD, ~1.16 midtone contrast, soft highlight roll-off to `255`), applied at zero extra CPU cost across native, xBRZ, clouds, and 4× HD layers.
- **Opt-in VRAM tile-miss diagnostic logger (`runtime/gfx_mod.c`):** Added zero-overhead `EGG_LOG_MISSES=1` (`env.txt`-gated) logging that deduplicates missed non-empty VRAM tiles in a 16,384-slot hash set and writes 80-byte records to `/data/eggoftime/tile_misses.bin` for HD pack coverage verification.

### Changed
- **Tightened PS5 System Settings menus (`runtime/display.c`):** Hid desktop and mobile-only rows (`Window mode`, `Second screen window`, `Discord status`, `Frame skip`, `V-Sync`, `Shader`) under `#ifdef EGG_PS5` in `display_setting_shown()`.

### Fixed
- **HD packer precedence inversion & palette-less sprite safety (`ps5/tools/pack_hd.py`):** Reversed last-writer-wins walk order from alphabetical (`frames/` → `screens/` → `sheets/`, where raw 8×8 tile sheets overwrote composed sprites and backgrounds) to **`sheets/` → `screens/` → `frames/`**, and added a safe synthetic palette fallback when `palette_for()` returns `None` for dynamically paletted ROM sprites.

### Documentation
- Updated `README.md` for `v0.5.1` Builder Kits, Dual-Layer HD Alpha-Blending, curated 4K PS5 defaults (`cfgver = 2` migration), `Auto` filter coupling, and the new `OLED` color profile.

### Verification
- **Windows Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Windows-v0.5.1.zip` (`157.9 MiB` / `165532071` bytes, `3458` entries)
- **Windows Builder Kit SHA-256:** `806e69ae15859ea703c85af6f9d82e39085894b260d359e55d65297e8128c730`
- **Linux/WSL2 Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Linux-v0.5.1.zip` (`103.5 MiB` / `108490984` bytes, `3296` entries)
- **Linux/WSL2 Builder Kit SHA-256:** `e56dc648b76ac95796106295c4fdd8b7da1452c7d29aef15962776d53019833c`
- **Clean-Room Verification:**
  - Native Windows `cmd.exe /d /c build.cmd` inside a folder path with spaces (zero WSL2): passed in `105.7s` (`eboot.bin` `68379402` bytes, SHA-256 `3c5cc341610a3dc17708b24688a7ae0122b79fa7f9ae25c029cb6e8ec56367a3`).
  - Isolated Linux `/tmp` extraction + `build.sh`: passed in `138s` (`eboot.bin` `68379402` bytes, SHA-256 `b22354897686a375ed26f3a4c478452c5b7aa902251a6c088363dbecbecab945` — exact byte-size parity with Windows).
  - Audit: all 71 prebuilt `runtime/*.o` objects confirmed free of `gen/` dependencies (`ninja -t deps`); zero ROMs, generated C files, binaries, upscaled packs, or commercial fonts in repository or either archive.
- **Hardware Verification:** Verified live on FW 13.42 PS5 confirming `cfgver = 2` default migration, tightened PS5 menus, `Auto` filter coupling, `OLED` color profile, Dual-Layer HD Alpha-Blending inside 2300 AD fogged domes, and full-game 4× HD rendering across NPCs, props, world maps, and rooms with a locally generated 138,416-tile v2 `hd_pack.bin`.

---

## [v0.5.0] — 2026-12-28

### Added
- **4K Binary HD Pack Streamer (`runtime/gfx_mod.c`):** Added `EGGHD01` 4 KiB-aligned binary pack support (`hd_pack.bin`) streamed directly from PS5 NVMe through a lock-free atomic fast path and thread-safe **128 MiB Clock-LRU cache** (`PACK_CACHE_SLOTS = 32768`, ~133 MiB total RAM, `< 5 ms` boot safely inside PS5's 1 GiB RAM limit). Automatically skips loose PNG directory scanning when `hd_pack.bin` is active while keeping `fonts/` and `steam/` active, and falls back to loose PNGs when absent.
- **Dual-Index Live-Palette Engine (`runtime/display.c`):** Added `indexed = 2` SWAR 17-step live DS palette blending per 32×32 HD texel (`idx0`/`idx1` with weight `0..16`) before `hd_mix()`, preserving 100% authentic live DS palettes across shared tilesets, BG3 mist/overlays, fades, animated Save Points and Time Gates, and palette-swapped enemies with smooth anti-aliased edges.
- **Clean-Room HD Pack Host Tooling (`ps5/tools/pack_hd.py`, `ps5/tools/convert_hd_livepal.c`):** Added portable CLI tools to pack user-supplied 4× PNG mod trees into 4 KiB-aligned `hd_pack.bin` archives (exact FNV-1a tile-key hashing, block deduplication, SHA-256 stamping) and convert v1 static-RGBA packs into v2 Dual-Index Live-Palette packs across 8 threads.

### Documentation
- Updated `README.md` for `v0.5.0` Builder Kits, `/data/eggoftime/mods/graphics/` paths, and an **Optional 4K HD Texture Packs & Custom Fonts** guide covering `pack_hd.py`, `convert_hd_livepal.c`, `Off (Pixel)` filter usage, and user-supplied bold `.ttf` + `font.ini` sizing (`9.5` / `7.5`).

### Verification
- **Windows Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Windows-v0.5.0.zip` (`157.9 MiB` / `165527194` bytes)
- **Windows Builder Kit SHA-256:** `708915d18a5a41d8952d2f885f4b4696c896de08dff43f6ab34b4231095cd371`
- **Linux/WSL2 Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Linux-v0.5.0.zip` (`103.5 MiB` / `108486107` bytes)
- **Linux/WSL2 Builder Kit SHA-256:** `c56464a25edc279b4a9a519ff9998e7fa300de188d07cd6f052da84aee424a19`
- **Clean-Room Verification:**
  - Native Windows `cmd.exe /d /c build.cmd` inside a folder path with spaces (zero WSL2): passed in `109.8s` (`eboot.bin` `68374010` bytes, SHA-256 `4ea4a6faa0ef678e95b820158ed96dc1465f611518c539156daa1afb45be394b`).
  - Isolated Linux `/tmp` extraction + `build.sh`: passed (`eboot.bin` `68374010` bytes, SHA-256 `e4d4b3f956fa24e54bb64aa2886d34f10980b657f9bd957f52cc6f377c379fca` — exact byte-size parity with Windows).
  - Audit: zero ROMs, generated C files, binaries, upscaled packs, or commercial fonts in repository or either archive.
- **Hardware Verification:** Verified on FW 13.42 PS5 with a full-game 51,817-tile v2 `hd_pack.bin` (`2 ms` cache init) and bold TrueType UI fonts (`font.ini` `9.5` / `7.5`), confirming clean shared tilesets (`Bg_0169`), drifting void mist (`Bg_0007`), animated Save Points/Time Gates, menus, and crisp text with **System Settings → Graphics filter** set to `Off (Pixel)`.

---

## [v0.4.4] — 2026-12-26

### Fixed
- **Controls menu button-icon thread-race crash (`runtime/ui_buttons.h`, `runtime/ui_buttons.c`, `runtime/ui_font.c`, `tools/battle_ui_test.c`):** Eliminated a `SIGSEGV` (`NULL` dereference in `draw_icon()` at `runtime/ui_font.c:246`) triggered when viewing **System Settings → Controls** with PlayStation face-button icons while the emulation thread concurrently rendered on-screen button prompts:
  - Replaced `ui_button_token()`'s shared process-wide `static UiButtonFace` return buffer with a caller-owned stack `UiButtonFace *out` parameter so concurrent UI and single-screen threads can never overwrite each other's icon state mid-draw.
  - Added defensive bounds guards on `family` in `ui_pad_face()` and on `f->symbol` (`UI_SYM_NONE < f->symbol <= UI_SYM_TRIANGLE`) in `draw_icon()`.

### Documentation
- Clarified across `README.md` and release notes that the *Chrono Trigger* DS ROM must be renamed to `CT.nds`.
- Replaced `README.md` screenshots with a 6×2 4K WebP side-by-side comparison grid (`docs/screenshots/`) and streamlined Linux/WSL2 Builder Kit instructions.

### Verification
- **Windows Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Windows-v0.4.4.zip` (`157.9 MiB` / `165524317` bytes)
- **Windows Builder Kit SHA-256:** `0ae37fee91f1d51d2abc5d8b46f6a60e457b5fcb75dab97b39a08a266e995a8a`
- **Linux/WSL2 Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Linux-v0.4.4.zip` (`103.5 MiB` / `108483230` bytes)
- **Linux/WSL2 Builder Kit SHA-256:** `3d931fe65d061c37e4d960e102dc010419bce1a130f41f4cf516c20fb0600f05`
- **Clean-Room Verification:**
  - Native Windows `cmd.exe /c build.cmd` inside a folder path with spaces (zero WSL2): passed (`eboot.bin` `68371242` bytes, SHA-256 `a749b2504fdf63a6d1885b707a6f8f982317ca96085282a61c859544687e24dc`).
  - Isolated Linux `/tmp` extraction + `build.sh`: passed (`eboot.bin` `68371242` bytes, SHA-256 `750b4856db12a55e6c42d03861fbf6a6eb32f77671ef6466d3a64992427fa256` — exact byte-size parity with Windows).
  - Audit: all 71 prebuilt `runtime/*.o` objects confirmed free of `gen/` dependencies (`ninja -t deps`); zero ROMs, generated C files, or binaries in repository or either archive.
- **Hardware Verification:** Rebuilt from scratch on Windows, deployed to FW 13.42 PS5, and verified loading and navigating **System Settings → Controls** with zero crashes and no `/data/eggoftime/crash.log` generated.

---

## [v0.4.3] — 2026-12-25

### Added
- **Zero-Install Portable Windows Builder Kit (`ps5/tools/build-win.py`, `ps5/tools/package-windows-kit.sh`):** Windows 10/11 (x64) users can now extract `PS5_EggOfTime-BuilderKit-Windows-v0.4.3.zip`, drop `CT.nds` beside `build.cmd`, and double-click to build `dist\PPSA99395\` natively in ~2 minutes with **zero WSL2, Ubuntu, Python, Clang, Visual C++ Redistributable, or Administrator requirements**:
  - Cross-compiled standalone static `ps5-native-tool.exe` (`1.3 MB`, MinGW-w64 + static `zlib 1.3.2`, stock `KERNEL32.dll`/`msvcrt.dll` only).
  - Bundled native `dsd.exe` (`0.12.1`) paired with `vcruntime140.dll`, official **Python 3.13.13** embeddable runtime, and stripped **LLVM/Clang/LLD 18.1.8** (`clang-18.exe`, `ld.lld.exe`, `llvm-nm.exe` via `llvm-mingw 20240619`, UCRT-only).
  - Pure-Python orchestrator (`build-win.py`) with 1:1 compile/link flag parity against `package-builder-kit.sh`, `link-title.sh`, and `radv-link.sh` (including `-fno-use-init-array` stripping, parallel C11 compilation, two-pass weak-symbol zeroing, `null_imports` guard, `libc.prx` SHA-256 verification, and native support for Windows paths containing spaces).
- **Host-tool licensing (`licenses/`, `LICENSING.md`):** Bundled `Python-PSF-2.0.txt`, `LLVM-Apache-2.0.txt`, and `MinGW-w64-winpthreads.txt` and updated `LICENSING.md` + `licenses/LICENSING.md`.

### Changed
- **Clear dual-platform Builder Kit naming (`ps5/tools/package-builder-kit.sh`):** Renamed the Linux/WSL2 Builder Kit output to `PS5_EggOfTime-BuilderKit-Linux-v0.4.3.zip` alongside `PS5_EggOfTime-BuilderKit-Windows-v0.4.3.zip`.
- **No console runtime changes:** The resulting PS5 `eboot.bin` is functionally identical to `v0.4.2` (`68370666` bytes); players already on `v0.4.2` do not need to reinstall on console.

### Documentation
- Updated `README.md` with **Option A: Windows (Zero Installs)** and **Option B: Linux / WSL2** build instructions and updated third-party credits.

### Verification
- **Windows Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Windows-v0.4.3.zip` (`157.9 MiB` / `165523665` bytes)
- **Windows Builder Kit SHA-256:** `919c35e60cf628624e402d99de74f2e3606af782896e21729aa6daeaad8045d3`
- **Linux/WSL2 Builder Kit Archive:** `PS5_EggOfTime-BuilderKit-Linux-v0.4.3.zip` (`103.5 MiB` / `108482578` bytes)
- **Linux/WSL2 Builder Kit SHA-256:** `55881715cfe0682bb96bd1b521345ad7b33d22c980ca86a136708543602daaf8`
- **Clean-Room Verification:**
  - Native Windows `cmd.exe /c build.cmd` inside a folder path with spaces (zero WSL2): passed (`eboot.bin` `68370666` bytes, SHA-256 `d9310c4ac881649ea6f1f1105aee5e3176baa6b8afa599d808b1dede8e0ab22e`, `ps5-native-tool.exe self --inspect` `integrity: valid`).
  - Isolated Linux `/tmp` extraction + `build.sh`: passed (`eboot.bin` `68370666` bytes, SHA-256 `82c9c74ae4cc61de631d742a9dfaf612549bab9d68f2e130fca70fef67ef4d3f` — exact byte-size parity with Windows).
  - Audit: all 71 prebuilt `runtime/*.o` objects confirmed free of `gen/` dependencies (`ninja -t deps`); zero ROMs, generated C files, or binaries in repository or either archive.

---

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
