# Master reference: HD-2D light map

The record of mapping the lights of the whole game: what was tagged where, and why. Changes are in [CHANGELOG.md](../CHANGELOG.md).

**To change or improve a light, start with [LIGHTS.md](LIGHTS.md):** [how the system works, with all limits](LIGHTS.md#1-how-the-system-works), [how to change lights](LIGHTS.md#2-how-to-change-lights),
[the checklist for every edit](LIGHTS.md#3-checklist-for-every-edit) and [the PS5 test](LIGHTS.md#4-after-the-ps5-test).

**State, 2026-12-31** (branch `claude/bold-meitner-8gca9v`): static glow finished, 1011 tags, a hundred and thirty-six areas complete: every named area of the game, and the one playable "? ? ?" room.
**Next: the [PS5 test](LIGHTS.md#4-after-the-ps5-test) and its adjustments, then the effects pass** (listed under "What comes next"). Unnamed and unused rooms were left alone on purpose.
"Complete" for an era leaves out the places new in the DS version (0x214 and up), which come last, and unnamed rooms. The unnamed rooms 0x1F1-0x1F6 are world maps, without tags:
0x1F1 Middle Ages (known from its exits only, not looked at), 0x1F2 Future, 0x1F3 Prehistory, and three for Antiquity: 0x1F4 the frozen ground, 0x1F5 the sky
(Zeal), 0x1F6 the ground after the disaster. On 0x1F4 the Skyway's domes pulse between purple and red (effects pass).

## Rules

- Never commit the ROM, extracted files, captures, pictures made from them, save files or generated code (`gen/`).
- Never tag by brightness alone. Characters, items, plants, food, appliances, clocks and eyes must not glow. Every tag comes
  from a box drawn by hand around one light, and is checked on the overlay.
- Tag and judge with xBRZ 4x, not the HD pack. Show before and after pictures of an area before going on to the next.
- `ps5/lights.txt` is the only light file. Do not keep test copies of it.

## What was done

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

### At most 8 rooms on a tile line

The game reads at most 8 rooms in one `loc=` (`LmTag.locs[8]` in `ps5_lightmap.c`). It **leaves out the whole line** if there are more, so the
light goes dark in every room it names, not only in those past the eighth. Ozzie's Fort made `candelabra` twelve rooms long and hit this.

- `tag.py` now splits a longer list by itself into several lines for the same tile, 8 rooms each. Write `LOCS` as long as needed.
  By hand, split it the same way: lines for one tile add up. A split counts as more tags (`candelabra`: 4 tiles, 8 lines).
- A light's own values have limits too (`radius` 4-300, for one). A value outside them leaves out the `light` line and every tile line of that kind.
- The overlays (`marks.png`, `marked.py`) and `frames.py` do **not** know the limit and show such a tag as good. Only the game tells: after
  `ba.sh`, its line `lights: ... tiles, ... tags` must not end in `(some lines left out)`, and its tags must equal those `tag.py` printed. `run/after-*/out.txt`
  names the lines left out.

### Never `pool=0` on a kind that blooms beside black

`solid=1` does not guard the bloom by itself. `hd2d_composite.frag` multiplies the bloom by `seen`, which keeps it off black only by the share in the mask atlas' alpha, and
`ps5_lightmap.c` works that share out as solid light / all cast light. With `pool=0` nothing is cast, the share is 0, and the bloom falls on black unguarded.

- Give the kind a small `pool`, about 0.15-0.2, and a `radius` wider than its bloom: the guard reaches only as far as the cast light. The cast light itself adds nothing on black, as it multiplies the picture.
- Measured on the Omen's pipes in 0x135, dark texels more than 8 brighter: 6.3% with `glow=0.7 pool=0.2 radius=20`, 12.3% with `glow=0.3 pool=0 radius=12`, 0.6% with `glow=0.3 pool=0.15 radius=56`,
  0.16% with `glow=0.2 pool=0.2 radius=64`, which ships.
- `thruster` has `pool=0` on purpose: the engines stand before a bright sky, not black, and any cast light stained the clouds.

### At most 64 lights cast light at once

`track()` in `ps5_lightmap.c` follows 64 lights (`LIGHTS_MAX`), found from the top of the picture down; the rest cast nothing. 0x051 shows hundreds of bulbs. The bloom has no such limit, as it works by texel.

- For such a crowd let `glow` do the work and keep `pool` tiny (`festoon`: 0.02), or only the top of the picture casts light, and it jumps as the camera scrolls.
- `solid=1` guards the bloom only where light is cast, so the bottom of the picture bloomed more than the top. `festoon` has `solid=0`, which is even; that is safe only because no void shows in 0x051.

### A big light is a box

`grow()` in `ps5_lightmap.c` joins all touching texels of a kind into one light, and `light_pool()` lights from the **box around it**, not from its shape. A lava lake with bays and islands is one box as big as the lake,
and it changes as the camera scrolls.

- Everything inside the box gets the full `pool`, rock and islands too. Keep `pool` low (`lava`: 0.45, `glow` 0.04, `haze` 0): the lava brightens a little, the rock beside it barely, and no edge of the box shows.
- More `glow` also washes out the ripples, as the lava is nearly full bright by itself.

### Two traps in the tagging scripts

- **Names in `lights_def.py` are shared:** a new predicate with an old one's name changes the old kind's tags. `blaze` did so to `idolflame`. After tagging, `diff OLD.txt ps5/lights.txt | grep '^<'` must show only lines you meant to change.
- **Crono in the box:** a fire's colours are also those of Crono's face and hands. Take the box where nobody stands (`lavaflame` comes from 0x28F alone) and let `LOCS` name the other rooms.

- **Mist in the box:** where mist drifts over a light, a colour predicate tags the mist's tiles too, and they cover the room. For a known light in other colours, name the kind in `RECOLOR` in `tag.py`: it takes only tiles that have the old kind, with exactly its texels.

### Checked, and not checked

- The PS5 build compiles and links cleanly with this code. **It has not run on a console: 60 fps frame pacing needs a live
  test.** On a PC, 45 lights at once cost about 2-2.3 ms of CPU a frame, against 0.7 ms before the haze.
- Both Builder Kits were packaged and built end to end with `lights.txt`, before the flame fix; not again since. The fix
  changes only sources and shaders the kits already carry.
- The Windows kit fails at signing when run from a `\\wsl.localhost\` path. Use a normal Windows folder.

## The PC workflow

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

### One area, step by step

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

### Good to know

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

## Where it stands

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

## What comes next, in this order

1. **The PS5 test** and the adjustments after it: [checklist](LIGHTS.md#4-after-the-ps5-test).
2. **The effects pass**, below. The static tagging is finished: all named areas are done, and the unnamed and unused rooms stay untouched.

**Left for a separate pass, on purpose, after the static tagging:** animated flame flicker and ripples, and battle and magic
effects, among them the Telepods' flash and the gate opening at Leene Square, and all save points together (dark until then). (`flame` already has the simple brightness flicker set by `flicker` and `speed`.)

**Still open:**

- The sanctum of Fiendlord's Keep (0x0AC) during the Magus fight: do its candelabra show, and should they then give light?
- **The upper half of the feast's bonfire (0x118) has no tile in the captures** (cause not found; a few patches of the ground and other sprites
  there have none either). It cannot be tagged, so only the lower half of the flame gives light. No seam shows in the PC pictures.
- **Blue and white blobs below the room in 0x133** (renderer, not tags; not fixed). The room ends above the bottom of the taller picture, and
  a moving layer, probably the time gate's, shows in the strip below it, with bloom. Seen with and without the lights.
- The live test on a PS5 for 60 fps frame pacing. Look at the lamps beside the moving belts of 0x07E, 0x27D and 0x293 too.
- **Torches go dark while a text box is open at the top** (renderer, not tags; not fixed). The lighting mask marks the box's
  rows, 30-93 of the picture's 248, as interface, but the room shown there still has its torches, just below the box as
  drawn. Those give no light until the box closes. Seen at `15 25 9` and `78 25 9`, where the guards stop Crono, and in 0x0F9 and 0x0FA. Likely
  place: `ui_px` and `mask_box_bgs` in `video.c` (`ps5/patches/egg-of-time.patch`).
