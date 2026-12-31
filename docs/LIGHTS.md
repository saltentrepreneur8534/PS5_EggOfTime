# The HD-2D light map

The light map says which texels of which native DS tiles give off light. Only what is tagged lights as a flame, lamp,
window or screen; nothing is guessed from brightness, so a yellow pie never glows because a yellow lamp does. It works
the same with xBRZ 4x and with an HD pack, as tiles are known by the hash of their native bytes (the key `hd_pack.bin`
uses). `lights.txt` holds hashes, texel masks and settings, no game data.

Since v0.5.3 the game comes with a `lights.txt` beside `eboot.bin` (`ps5/lights.txt` in the source). Your own,
`/data/eggoftime/mods/lights/lights.txt`, is read after it: its tags add to the shipped ones and win where both name a tile.

**Mapped so far:** Norstein Bekkler's tent (0x1B2) and the houses of Truce, Present (0x00C-0x012), Guardia
Castle in the Present and the Middle Ages, its dungeon, Medina, the End of Time, Crono's and Lucca's houses, Melchior's Cabin, the Forest Ruins,
Heckran Cave, Porre, Fiona's Shrine with the campfire scene, Choras, the Present's Sun Shrine, the Northern Ruins, and the Middle Ages' Truce, Manolia Cathedral, Dorino, Porre, Fiona's Villa, Frog's burrow, the Magic Cave, Fiendlord's Keep, Ozzie's Fort, Choras, Giant's Claw and the Sun Shrine, and the Future's domes (Bangor, Trann, Arris with its substructure, Proto, Keeper's), Derelict Factory, Abandoned Sewers, Geno Dome, Sun Temple and Sun Shrine, and Prehistory's Ioka, Reptite Lair, Tyranno Lair and Sun Shrine, and Antiquity's Enhasa, Kajar, Zeal Palace, Surviving Village, Sun Shrine, Ocean Palace and Blackbird, and the Black Omen, and the Lost Sanctum's Primeval Fortress, Tower of the Ancients, Mount Emerald's cave (0x29C) and Winding Passage (Prehistory and Middle Ages), and the Dimensional Vortex' Ancient Keep, Curious Village, Volcano, Temporal Research Lab, the lit ones of its rooms that use earlier areas again, the Castle and Household Dreamscapes, the Arena of the Ages, Leene Square by night (0x051), and Lucca's and Crono's houses in their scripted scenes (0x159, 0x18F). `v0.5.4` adds what glows by itself all over the game: save points, time gates, the Skyway's and Land Bridge's teleporters, the Telepods, the Black Omen's beam pads, the foot of the shaft of light in the Small Cave and the Lost Sanctum, and the Temporal Research Lab's arcs. Lava, water and gates also ripple or shimmer in place, and battle, boss and room effects light what is around them without tags. 1246 tags in all, on 1009 tiles, in 69 kinds. So some places in the next list now have such a light, but no lamps or windows. Leene Square by day, Guardia Forest, Zenan Bridge, West Cape, Fiona's Forest, and the Middle Ages' Truce Canyon, Guardia Forest, Zenan Bridge, Denadoro Mountains, Cursed Woods and Sunken Desert, and the Future's Site 16, Site 32 and Death Peak, and Prehistory's Mystic Mountains, Forest Maze, Hunting Range, Laruba Ruins, Dactyl Nest and Tyranno Lair Ruins, and Antiquity's Skyway, Land Bridge, Small Cave, Algetty, Terra Cave, Mudbeast Den, Mountain of Woe and North Cape, and the Lost Sanctum's Mount Emerald (outdoors), Great Southern Swamp, Great Bridge, Southern Glade, Lightless Cave, Village and Millennia Wood, and the Dimensional Vortex' Planar Interstice, Strath, Hallowed Falls, Nameless Cave, Frozen Cliffs, Twilight Grotto, Leene Square Dreamscape and the other rooms that use earlier areas again, and Time's Eclipse and the other scripted scenes, were checked and have no lights to tag. The candelabra in the sanctum of Fiendlord's Keep (0x0AC) are painted black and not tagged; the Magus fight there was not checked. The Present, the Middle Ages, the Future, Prehistory, Antiquity, the Black Omen and the Lost Sanctum are complete, but for the other places new in the DS version, though not every screen of Arris Dome's substructure was seen, nor the sealed doors open, nor every screen of the big rooms of Site 16 and 32, the Derelict Factory, the Abandoned Sewers, Geno Dome, Death Peak, Mudbeast Den, the Mountain of Woe, Ocean Palace, the Blackbird, the Black Omen and the Lost Sanctum, nor the factory with its lasers off, nor the boss fights of the Sun Temple, Tyranno Lair, the Black Omen and the Lost Sanctum. The Dimensional Vortex is complete too, though only one view of the Planar Interstice was seen, not every screen of its big rooms, and not its fights. So are Time's Eclipse, the Arena of the Ages and the scripted scenes: every named area is done, and so is the effects pass (`v0.5.4`). The full order, and how to capture and tag rooms on a PC without the
console, are in [MASTER_REFERENCE.md](MASTER_REFERENCE.md#7a-hd-2d-light-map-complete-reference-v053).

## Contents

1. [How the system works](#1-how-the-system-works): the file, loading, drawing, and every hard limit
2. [How to change lights](#2-how-to-change-lights): quick tuning, structural edits, tagging on the console
3. [Checklist for every edit](#3-checklist-for-every-edit)
4. [After the PS5 test](#4-after-the-ps5-test)

What was tagged room by room, and why some things stay dark, is in [MASTER_REFERENCE.md](MASTER_REFERENCE.md#7a-hd-2d-light-map-complete-reference-v053).

## 1. How the system works

In short: `lights.txt` names texels of tiles and gives each a **kind** (`flame`, `lamp`, ...). When a tagged texel is on screen it does two separate things:

- **It blooms** (`glow`). This works texel by texel, for any number of texels.
- **It becomes part of a light** (`pool`, `radius`, `haze`, `dim`) that falls on the floor, walls and characters. This works on at most 64 lights.

### The file: `ps5/lights.txt`

One entry a line; `#` starts a comment line. A line not understood is left out and named in the log.

```
tile <hash, 16 hex digits> <4|8 bits per pixel> <texels, 16 hex digits> <kind> [loc=1c,2f]
light <name> [like=<kind>] [color=ffb060|auto] [shape=pool|shaft] [glow=] [pool=] [radius=] [flicker=] [speed=] [skew=] [dim=] [haze=] [reach=] [solid=] [ripple=] [shimmer=] [wave=flame|pulse|hum]
room <location, hex> ambient=<0.2-1>
```

- `loc`: the rooms the tag holds in, in hex; without it, all. **At most 8 a line:** a line with more is left out whole and lights nothing.
  For more rooms, repeat the line with the rest; lines for one tile add up (the PC workflow's `tag.py` does this by itself).
- `texels`: bit `y * 8 + x` is the texel at x, y of the unflipped tile.
- `light` changes a built-in kind or makes a new one. It must come before the tiles that use it. A new kind starts as `lamp`.
- `room` sets how much of a room's own brightness is left between its lights, in place of the kinds' `dim`.

| Setting | Range | Meaning |
|---|---|---|
| `color` | | The light's colour; `auto` takes the texels' own |
| `glow` | 0-4 | How strongly the texels themselves bloom |
| `pool` | 0-4 | How strongly the light falls on the floor, walls and characters |
| `radius` | 4-300 | How far, in DS pixels |
| `flicker`, `speed` | 0-1, 0-20 | How much it flickers and how fast. Each light keeps its own time, up to 10% faster or slower |
| `wave` | | How it flickers: `flame` (swells and licks, now and then a sinking), `pulse` (a slow, uneven breath), `hum` (a fine shiver, now and then a dip). `magic` has `pulse`, `neon` has `hum`, the others `flame`; copies made with `like=` follow. Nothing shows with `flicker=0` |
| `skew` | -2 to 2 | A shaft's slant: columns right per row down |
| `dim` | 0-1 | How far the room darkens around the light |
| `haze` | 0-1 | How much of the light shows in the air: a halo around a `pool`, rays in a `shaft`. Never in the flat dark outside a room |
| `reach` | 0.1-1 | How far the halo of a `pool` goes, as a share of `radius` |
| `solid` | 0-1 | How much the light keeps to what can be seen: at 1, as for `flame`, black stays black. Works only where the light is cast: with `pool=0` the bloom is not held back |
| `ripple` | 0-1.5 | Since v0.5.4: the texels sway like a liquid, by at most about this many native pixels (`water` 0.7, `lava` 1.1). Only the picture moves, never the light |
| `shimmer` | 0-1.5 | Since v0.5.4: the texels tremble (gates). With `ripple` on the same kind, the air up to 16 pixels above trembles instead, as over lava |

| Built-in kind | For |
|---|---|
| `flame` | Torches, candles, fireplaces |
| `lamp` | Lamp posts, lanterns |
| `litwindow` | A lit window seen from outside at night |
| `sunwindow` | Daylight coming in: a shaft below the window |
| `neon` | Screens, tubes, panels, in their own colour |
| `magic` | Save points, gates, in their own colour, pulsing |

Two kinds and one tile from the shipped file, as an example:

```
light hearth like=flame pool=1.6 radius=80 dim=0.15                    a softer flame
light dreamlamp like=lamp color=ffb860 haze=0.15 solid=1               a warm lamp that keeps off black
tile a06b91164d4bf1bd 4 00000000000060f0 dreamlamp loc=287,159,18f     six texels of one tile, in three rooms
```

(The notes at the right are not part of the file.)

- **The hash** is the 64-bit FNV-1a hash of the tile's native bytes, begun with the bit depth. The same picture in other colours is the same tile, as colours come from the palette:
  that is why blue torches were first lit orange, and why kinds are held to rooms with `loc=`. A picture drawn anew has another hash, so each frame of a flame and each background behind it is a tile of its own.
- **`like=` copies** the other kind as it is at that line. Changing `flame` later does not change `hearth`.
- **Which tag wins:** the last line in the file that names the texel and holds in the room. A tag with `loc=` for this room must come after the general one.

### From the file to the picture

| Step | Where | What happens |
|---|---|---|
| Load | `lm_poll()`, `load_tables()` in `ps5/src/ps5_lightmap.c` | Reads the built-in kinds, then `lights.txt` beside `eboot.bin`, then `/data/eggoftime/mods/lights/lights.txt` over it. While **Light tools** is on, a changed file in `mods/lights` is read again in about two seconds |
| Find | `lm_tile()`, `lm_light_at()`; hooks for `video.c` in `ps5/patches/egg-of-time.patch` | Hashes the native tiles drawn and looks each pixel's texel up. A light under a blended layer counts only if it has at least a quarter share |
| Group | `grow()`, `track()` | Joins tagged texels into lights, and follows them from frame to frame |
| Light | `light_pool()`, `lm_build_atlas()` | Works out the light on the CPU at half the DS resolution, and packs it into one texture: the layer mask, the tagged texels, the cast light, the light in the air |
| Bloom | `ps5/shaders/hd2d_extract.frag`, `hd2d_kawase.frag` | Tagged texels bloom by `glow`, with no brightness threshold; the blur spreads them |
| Compose | `ps5/shaders/hd2d_composite.frag` | Scene x (`dim` + cast light), then relief turned toward the light, then bloom, `haze` and the era's colour grade. Text boxes and other interface are left as they are |

- **Cast light multiplies the picture.** It cannot brighten pure black. Only bloom and `haze`, which are added, can.
- **The preset scales everything:** cast light x0.70, bloom x0.38 and dimming x0.60 in Subtle; 1.20, 0.82 and 1.0 in Rich. All shipped values were judged in **Subtle**.
- **`dim`** is the strongest of the lights in view, for the whole picture, not a sum. A `room` line replaces it.

### How texels become lights: `grow()`

The picture is cut into cells of 4x4 pixels. `grow()` joins cells of the **same kind** that touch, also at the corners, into one light. `light_pool()` then lights from the **box around it**, not from its shape.

- A small flame makes a small box, and looks right. A lava lake with bays and islands makes one box as big as the lake: everything in it, rock too, gets the full `pool`, and the box changes as the camera scrolls.
  So big areas stay gentle (`lava`: `pool=0.45 glow=0.04 haze=0`); with more, the box's edges show and the ripples wash out.
- Things 8 pixels or more apart with a gap of a whole cell stay apart. Each bulb in 0x051 is a light of its own, hundreds in all.
- A cell holds one kind only, the first found. Two kinds within the same 4 pixels: one of them casts nothing there.
- `track()` matches a light to the frame before if it moved less than 18 pixels; otherwise it fades in anew, over about a sixth of a second. Fast lamps can so stay dim (the belts, section 4).

### Reactive light (v0.5.4)

Battle, boss and room effects have no tile to tag, so they light the scene without `lights.txt`. The mixer in `video.c` marks their pixels, and `lm_build_atlas()` adds those up in a coarse grid, blurs it, smooths it over time and adds it to the cast light and the haze, in the effects' own colours.

- **In every fight:** glowing or additive sprites, blended or bright effect backgrounds, and the coloured backdrop of a spell.
- **Outside fights:** only in the rooms of `react_rooms[]` in `ps5_lightmap.c`.
- It takes none of the 64 lights, and it fades out as effects fill or whiten the picture, so flashes do not wash it out.
- There is nothing to set in `lights.txt`. The preset scales it like any other light.

### Ripples and shimmer (v0.5.4)

`ripple_mask()` in `ps5_lightmap.c` writes a strength for every native pixel into the alpha byte of the layer mask: 128 is still, above it a liquid, below it a tremble. `hd2d_composite.frag` shifts where it reads the scene by that much. No extra pass, and no work at all when nothing in view ripples.

- **What never moves:** sprites, text boxes and menus, black, the shore, and the picture's edge. A pixel moves less the nearer it is to anything of another sort (half the distance less one), so no colour crosses a border. Narrow streams therefore hardly move.
- **Under a translucent sprite** a surface keeps still too. Waterfalls drawn as blended layers do ripple.
- **The preset scales it:** x0.80 in Subtle, 1.0 in Rich. Off with HD-2D Lighting off.
- **A kind with `glow=0 pool=0`** that only ripples (`water`) gives no light and takes none of the 64 lights.
- **Water lines are written by hand:** the 105 `water` tile lines stand in `HEAD` in `lights_def.py`, right after the kinds, so any light tag on the same texel wins. `ripple_tiles.c` found them: tiles that are water in full wherever the room draws them.
- **Left out on purpose:** Heckran Cave (0x031) draws its water with the same tiles as dry floor in the same room. The still pools in 0x053 and 0x214 and the Twilight Grotto are not tagged either.

### Hard limits

| Limit | What happens past it | What to do |
|---|---|---|
| **8 rooms** in one `loc=` | The whole line is left out: dark in every room it names | Repeat the line with the other rooms. `tag.py` splits by itself |
| **`radius` 4-300**, and the other ranges in the table above | The `light` line is left out. A **new** kind then does not exist, so all its tile lines go too; a kind that existed keeps its old values | Stay in range, also for a kind that gives no light: `unlit` has `radius=4`, not 0 |
| **64 cast lights** at once (`LIGHTS_MAX`), found from the top of the picture down | The rest cast nothing and dim nothing, but still bloom | For crowds let `glow` do the work and keep `pool` tiny |
| **`pool` above 0 beside black** | With `pool=0` nothing guards the bloom, and it spills onto the void, whatever `solid` says | `solid=1`, `pool` about 0.15-0.2 or more, and a `radius` wider than the bloom (`omenpipe`: `glow=0.2 pool=0.2 radius=64`) |
| **`solid=1` reaches only as far as the cast light** | Beyond `radius`, or for lights past the 64th, the bloom is unguarded | Wider `radius`; see the exceptions |
| Order | A tile line whose kind is not defined **above** it is left out | Kinds at the top |
| Kind names up to 23 characters, 254 kinds, lines under 512 characters | The line is left out | |

How the guard works: the composite holds light and bloom back where the picture is darker than about 14 of 255, and lets all through from about 51. `solid` is how much of that applies, as a share of the light cast at that spot. No cast light, no share.

**Exceptions to the `pool` rule, on purpose:**

- `thruster` (0x16E): `pool=0`. The engines stand before a bright sky, not black, and cast light stained the clouds.
- `festoon` (0x051): `pool=0 solid=0`. With hundreds of bulbs, `solid=1` guarded only those near the top 64, so the bottom of the picture bloomed more. With `solid=0` it is even. Safe only because no void was seen in 0x051.
- `unlit`: `glow=0 pool=0`. It gives no light at all, so there is nothing to guard.

**Tiles that must never be tagged.** A tag holds wherever its tile is drawn, so a box that catches a character's tile makes that character glow all over the game. This happened with Crono at the Omen's pipes. `SKIP` in `tag.py` lists five
tiles that are never tagged: two of Crono's, and three of fireplace logs that are also painted under cooking pots. Take boxes where nobody stands, and run `where.py` after tagging.

## 2. How to change lights

| You want to | Use |
|---|---|
| Make a light stronger, weaker, wider, another colour | **A** |
| Light something new, stop something from glowing, change rooms, a room in other colours | **B** |
| Tag a light while sitting at the PS5 | **C** |

**Where the truth is:** `ps5/lights.txt` ships, but `build/pc-capture/tag.py` **writes it whole** from `build/pc-capture/lights_def.py`. A change made only in `ps5/lights.txt` is lost at the next `tag.py`. Always end up with the change in `lights_def.py`.
The kinds (`light` lines) are in `HEAD`, its first line: one long string, with `\n` between the lines.

### A. Quick tuning: no new captures

**Which setting?**

| What you see | Change |
|---|---|
| The flame or bulb itself is too bright, or its blur too wide | `glow` down |
| Floor and walls around it too bright or too dark | `pool` |
| The light ends too soon, or reaches too far | `radius` |
| Fog around the light, or rays too visible | `haze` down; `reach` for a halo's size |
| The whole room is too dark near it | `dim` down |
| Wrong tint | `color`; `auto` follows the texels |
| Light on the black around a room | `solid=1`, and the `pool` rule above |
| Everything everywhere too strong or too weak | Not a kind: the preset, or `light_s`, `bloom_i`, `dim_s` in the patch (then rebuild the game) |

**Step 1, try it on the PS5.** Put a file with only the changed settings at `/data/eggoftime/mods/lights/lights.txt`:

```
light festoon glow=0.4
```

- That is the whole file. It changes the kind for all shipped tags. Name only what changes, and leave out `like=`, which would reset the rest.
- With **System Settings → Picture → Light tools** on **Show lights**, saving a new file takes effect in about two seconds. Set it to **Off** to judge: the file stays loaded. Set it to **Show lights** again for the next try.
- Kinds made with `like=` do not follow: to change all torches, name `flame` and each of its copies (`grep 'like=flame' ps5/lights.txt`).
- **Delete the file when done**, or it goes on winning over the shipped one.

**Step 2, make it permanent.** From the root of the repository:

```
W=build/pc-capture
cp ps5/lights.txt $W/lights.before-tune.txt; cp $W/lights_def.py $W/lights_def.before-tune.py
bash $W/ba.sh subtle "fest 51 24 21"; cp $W/run/ba-subtle.png $W/run/ba-old.png     # the state before the change
sed -i 's/\(light festoon [^\\]*\)glow=0.5/\1glow=0.4/' $W/lights_def.py              # or edit HEAD by hand
MARK=0 python3 $W/tag.py                                                           # about a minute; prints the tags
diff $W/lights.before-tune.txt ps5/lights.txt                                      # only the light line may differ
bash $W/ba.sh subtle "fest 51 24 21"                                               # compare with ba-old.png
```

`ba.sh` shows the room **without any lights** on the left, not the earlier version: hence `ba-old.png`. No capture is needed, as the tiles do not change.
For a quick look only, editing the `light` line in `ps5/lights.txt` and running `ba.sh` is enough; then make the same change in `lights_def.py`.

**Step 3, put it on the console.** Close the game first.

```
bash ps5/tools/build.sh
bash ps5/tools/deploy.sh
```

- `build.sh` always copies `lights.txt` into `dist/PPSA99395/`, and `deploy.sh` always uploads it. If only `lights.txt` changed, `cp ps5/lights.txt dist/PPSA99395/lights.txt` in place of the build is enough.
- **With a Builder Kit:** put the changed file at `ps5/lights.txt` inside the kit and build again, or copy it over `dist/PPSA99395/lights.txt`. By hand or over FTP, upload `lights.txt` next to `eboot.bin`, and make sure it is replaced: some tools skip files of the same size.
- After a change to `ps5_lightmap.c` or `ps5_hd2d.c`, also run `bash build/pc-capture/rebuild.sh` for the PC game; for shaders, `ps5/tools/build-shaders.sh` first.

### B. Structural edits: tiles, rooms, new kinds

`lights_def.py` holds the kinds (`HEAD`), the colour predicates and the list `L`: capture, kind, description, predicate, boxes. `tag.py` holds the rules on top:

| In `tag.py` | What it does |
|---|---|
| `LOCS` | The rooms a kind holds in. Any number; for **all** tiles of that kind |
| `ROOMONLY` | Kinds held to the room their capture is of |
| `ONLY` | The only tiles a kind may take, for lights whose colours the walls or characters share |
| `SKIP` | Tiles never tagged |
| `RECOLOR` | A kind that takes exactly the texels an earlier kind has tagged, in other colours |
| `NOSHAFT` | Captures whose windows share tiles with the shafts painted below them |

Tiles of one flat colour are held to their room by themselves.

**The workflow.** `W=build/pc-capture`; `loc` in hex, `x y` in tiles of 16 pixels; a capture is named `cLOC_X_Y`.

1. **Back up:** `ps5/lights.txt`, `lights_def.py` and `tag.py`, as `*.before-NAME.*`.
2. **Find the room:** `regions.py WORD` for ids and save points, `exits.py 15` for entrances. Neither: `scout.sh "15 25 9"`, up to four rooms, and look at `run/scout.png`.
3. **Capture, if there is none:** `capall.sh "15 25 9" "15 40 9"`, then `chk.py c15_25_9 c15_40_9`: did each reach its room?
4. **What is lit already?** `marked.py OUT.png COLS MUL NAME` shows the shipped tags in magenta; `anyroom.py NAME` names kinds whose tiles are here but held to other rooms. Often adding the room to `LOCS` is all it takes.
5. **Find the light:** `crop.py` enlarges a part of a capture; `anim.py` and `live.py` show what moves or pulses (useless under drifting fog); `dump.py` and `tilesat.py` give a box's colours and tiles.
6. **Edit** as below, then `MARK=0 python3 $W/tag.py`, and once the boxes are final `python3 $W/tag.py` in full for `run/marks.png`.
7. **Check** by section 3.

**The usual edits**

- **Add a light:** a line in `L`, with a tight box and a predicate for the light's colours. Take a new name for a new predicate: an old name changes the old kind's tags.
- **Remove a light:** delete its box, or its line in `L`. If the tile is also a real light elsewhere, hold the kind to its rooms or switch the tile off, below.
- **Hold a kind to rooms, or add a room:** edit `LOCS`. Other rooms get none of it. To light one room differently, make a new kind and give it that room, with its lines **after** the old kind's.
- **The same light in other colours (`RECOLOR`):** add `'newkind':'oldkind'`, the rooms in `LOCS`, and boxes from a capture of **that room**; the predicate is `anycol`, as only texels the old kind has are taken, so no mist or wall is caught.
  Example: `dreamlamp` is `lamp` for 0x287, 0x159 and 0x18F. Each needed boxes of its own, as the lamp stands before other backgrounds there and so has other tiles.
- **Switch a false light off (`unlit`):** first try a tighter box, `ONLY`, `SKIP` or `LOCS`. If the tile is a real light in one room and bare rock in another, tag it there as `unlit` and name the room in `LOCS`.
  All tiles of `unlit` go dark in all its rooms, so for a room where they are real flames make a second kind (`light unlit2 like=unlit`).

**The scripts, and when**

| Script | Answers |
|---|---|
| `scout.sh "loc x y"...` | What does the room look like, and does this position work? |
| `capall.sh "loc x y"...` | Captures any number of rooms, four at a time |
| `chk.py NAME...` | Did each capture reach its room? |
| `crop.py OUT.png COLS MUL NAME@x,y,w,h...` | Where exactly is the light? |
| `anim.py OUT.png NAME...`, `live.py NAME...` | What moves, and how? |
| `anyroom.py NAME...` | Are there known light tiles here, held to other rooms? |
| `where.py KIND...` | In which rooms does this kind show? Finds a caught sprite at once |
| `who.py KIND NAME...` | Which tile of a kind marks the wrong thing? |
| `last.py OLD.txt [NAME]...` | Which captures changed against the old file? |
| `void.py NAME...` | After `ba.sh`, for its names: is black still black? |

All others are in the [workflow table](MASTER_REFERENCE.md#the-pc-workflow).

**Two rules for the PC**

- **Never run `elc.py` as a command.** It loads every capture at once: 26 GB of memory for 1,249, and there are over 1,500 now. Use `crop.py` and `chk.py`. The other scripts only borrow its code.
- **Never more than four games at once.** `capall.sh`, `scout.sh` (with up to four rooms) and `ba.sh` keep to it, but only one of them may run at a time, and no `tag.py`, `last.py` or `where.py` beside them.
  With more, the timed keys are missed and the picture shows the load menu or the wrong room.

### C. Tagging on the console, without the PC tools

1. On the PS5: **System Settings → Picture → HD-2D Lighting** on, then **Light tools → Capture rooms**.
2. Walk into a room and stand still for about three seconds. Each capture is saved to
   `/data/eggoftime/light_captures/locXXX_NNN.elc`. Walk on (64 pixels or more) and stand still again for the next part of
   a big room. At most 200 are saved each time the game runs. Captures hold game pictures: keep them to yourself.
3. Copy them to a PC and open `ps5/tools/light_tagger.html` in a browser.
4. Drag a box around one light, set the brightness until only the light itself is magenta, choose the kind, **Tag it**.
   Every frame of a flame's animation is tagged at once.
5. **Save lights.txt** and copy it to `/data/eggoftime/mods/lights/lights.txt`. With **Light tools** on **Show lights** or
   **Capture rooms** the game picks up a new file in about two seconds; otherwise when it next starts.

**Show lights** dims the picture, paints tagged texels in their light's tint and shows how far each light reaches. Blue
marks what lights without a tag: the DS's own additive layers, translucent bright sprites and 3D effects.

A tag holds wherever the game uses that tile. If it turns up lit somewhere it should not, tag it with **Only in this
room**. The tagger does so on its own for tiles of one plain colour.

**Text boxes:** at 100% zoom, torches in the rows of an open text box at the top give no light, and a capture made then has no
tiles there. Up to v0.5.3 this was so zoomed out too. Capture zoomed out, or without a text box.

## 3. Checklist for every edit

1. **Tags printed:** note the number `tag.py` prints (1141 as shipped; the 105 `water` lines in `HEAD` are not counted, so the file holds 1246).
2. **Only the intended lines changed:** `diff OLD.txt ps5/lights.txt | grep '^<'` shows nothing you did not mean to change.
3. **Regression over all captures:** `python3 $W/last.py OLD.txt` names every capture in which a texel's kind changed. Only rooms you meant may appear.
   It compares kinds, not settings: a new `glow` or `radius` shows only in pictures.
4. **No stray tiles:** `python3 $W/where.py KIND` for each new or changed kind. A few texels in many rooms means a sprite was caught: use `SKIP`.
5. **Pictures:** `bash $W/ba.sh subtle "name loc x y" ...` gives 1080p, xBRZ 4x, Subtle, in `run/ba-subtle.png`. Look at the changed rooms and at one unchanged room with the same kind. Rooms with blinking lights or fog never match exactly.
6. **The game took every line:** `grep 'lights:' $W/run/after-subtle-NAME/out.txt` must end in the same number of tags, **without** `(some lines left out)`; the lines before it name what was left out. The overlays do not know the limits; only the game tells.
   Shipped now: `1009 tiles, 1246 tags, 69 kinds`.
7. **Black stays black:** `python3 $W/void.py NAME`. Beside a void aim for under about 0.5% of dark texels more than 8 brighter; more needs a reason you can see, such as moving mist, a blinking light or dark foliage beside a lamp.
8. **On the console** the same line is in `/data/eggoftime/eggoftime.log`, new at each start. With a file in `mods/lights` there are two lines, the second counting both files: a full copy of the shipped file shows as 2492 tags.
9. **Commit** `ps5/lights.txt` and the documents only. Never the ROM, captures, pictures from them, saves or `gen/`.

**Do not wipe `build/pc-capture/`.** It holds the generator (`tag.py`, `lights_def.py`), all helper scripts, the headless PC game and the captures. `build/` is git-ignored, so **it exists only on this PC**: a fresh clone does not have it, and
`git clean -x` or deleting `build/` destroys it. `lights.txt` alone cannot bring back the boxes, predicates and rules. A backup needs the scripts, `base.sav`, `out/`, and from `run/` the folders `c*` and `app0`, the link folder `a` and `*.state`; the rest of `run/` can go.

## 4. After the PS5 test

**v0.5.4 passed on a PS5**, built from the Windows Builder Kit: Subtle and Rich, with xBRZ 4x and with an EggHD Studio `hd_pack.bin` (Mods: On), `1009 tiles, 1246 tags, 69 kinds`, no line left out. Ticked below is what that test covered; the rest is still worth a look.

**Before testing a new build:** install it, or put the current file on the console (section 2, A, step 3), delete any old `/data/eggoftime/mods/lights/lights.txt`, set HD-2D Lighting to Subtle, and check the log line (section 3, 8).

- [ ] **Moving belts, 0x07E, 0x27D (rides on into 0x293) and 0x293:** the lamps beside the belts should glow steadily. On the PC they hardly do, probably because it drops frames and a lamp then moves more than the 18 pixels `track()` allows. If they stay dim at 60 fps, that limit is the place to look, not `lights.txt`.
- [x] **Leene Square by night, 0x051:** do the bulbs' halos lift the dark trees too much? On the PC 42% of the dark texels in the wooded view got brighter, partly from a different blink phase. Toned down since and approved on the TV (`glow` 1.3, now 0.5).
- [x] **Overall balance on the TV:** approved in Subtle and Rich. What to look at: torches, windows and halos at normal viewing distance, a dark room (0x0AC), a bright one, and a void (End of Time, 0x1D0). Everything too strong or weak: try the presets before changing kinds.
- [x] **Frame pacing:** 59.8-60.2 fps in the rooms measured, with up to 34 lights and in a battle. No figures were noted for 0x051 (64 lights) or for rooms full of lava, so those are the ones to measure next. The `perf:` lines in `/data/eggoftime/eggoftime.log`, one every 10 seconds, give the frame rate, late frames and milliseconds for each step ([what they mean](MASTER_REFERENCE.md#logging-and-frame-times)).
- [x] **Torches and braziers:** each flickers in its own time. Approved. Too lively: `flicker` down.
- [x] **Save points, gates, teleporters, reactive light in battles, ripples and shimmer:** approved.
- [ ] **Text boxes:** zoomed out, torches just below a box at the top now stay lit.

Note for each finding the room, the light, and what is wrong ("0x051, bulbs, too bright"): that is enough to pick the setting in section 2.

The effects pass is described in [section 7B](MASTER_REFERENCE.md#7b-the-v054-effects-pass) of the master reference, and what is still open [here](MASTER_REFERENCE.md#what-comes-next-in-this-order).
