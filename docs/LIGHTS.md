# The HD-2D light map

The light map says which texels of which native DS tiles give off light. Only what is tagged lights as a flame, lamp,
window or screen; nothing is guessed from brightness, so a yellow pie never glows because a yellow lamp does. It works
the same with xBRZ 4x and with an HD pack, as tiles are known by the hash of their native bytes (the key `hd_pack.bin`
uses). `lights.txt` holds hashes, texel masks and settings, no game data.

The game comes with a `lights.txt` beside `eboot.bin` (`ps5/lights.txt` in the source). Your own,
`/data/eggoftime/mods/lights/lights.txt`, is read after it: its tags add to the shipped ones and win where both name a tile.

**Mapped so far:** Norstein Bekkler's tent (0x1B2) and the houses of Truce, Present (0x00C-0x012), Guardia
Castle in the Present and the Middle Ages, its dungeon, Medina, the End of Time, Crono's and Lucca's houses, Melchior's Cabin, the Forest Ruins,
Heckran Cave, Porre, Fiona's Shrine with the campfire scene, Choras, the Present's Sun Shrine, the Northern Ruins, and the Middle Ages' Truce, Manolia Cathedral, Dorino, Porre, Fiona's Villa, Frog's burrow, the Magic Cave, Fiendlord's Keep, Ozzie's Fort, Choras, Giant's Claw and the Sun Shrine, and the Future's domes (Bangor, Trann, Arris with its substructure, Proto, Keeper's), Derelict Factory, Abandoned Sewers, Geno Dome, Sun Temple and Sun Shrine, and Prehistory's Ioka, Reptite Lair, Tyranno Lair and Sun Shrine, and Antiquity's Enhasa, Kajar, Zeal Palace, Surviving Village, Sun Shrine, Ocean Palace and Blackbird, and the Black Omen, and the Lost Sanctum's Primeval Fortress, Tower of the Ancients, Mount Emerald's cave (0x29C) and Winding Passage (Prehistory and Middle Ages), and the Dimensional Vortex' Ancient Keep, Curious Village, Volcano, Temporal Research Lab, the lit ones of its rooms that use earlier areas again, and the Castle and Household Dreamscapes: 916 tags. Leene Square, Guardia Forest, Zenan Bridge, West Cape, Fiona's Forest, and the Middle Ages' Truce Canyon, Guardia Forest, Zenan Bridge, Denadoro Mountains, Cursed Woods and Sunken Desert, and the Future's Site 16, Site 32 and Death Peak, and Prehistory's Mystic Mountains, Forest Maze, Hunting Range, Laruba Ruins, Dactyl Nest and Tyranno Lair Ruins, and Antiquity's Skyway, Land Bridge, Small Cave, Algetty, Terra Cave, Mudbeast Den, Mountain of Woe and North Cape, and the Lost Sanctum's Mount Emerald (outdoors), Great Southern Swamp, Great Bridge, Southern Glade, Lightless Cave, Village and Millennia Wood, and the Dimensional Vortex' Planar Interstice, Strath, Hallowed Falls, Nameless Cave, Frozen Cliffs, Twilight Grotto, Leene Square Dreamscape and the other rooms that use earlier areas again, were checked and have no lights to tag. The candelabra in the sanctum of Fiendlord's Keep (0x0AC) are painted black and not tagged; the Magus fight there was not checked. The Present, the Middle Ages, the Future, Prehistory, Antiquity, the Black Omen and the Lost Sanctum are complete, but for the other places new in the DS version, though not every screen of Arris Dome's substructure was seen, nor the sealed doors open, nor every screen of the big rooms of Site 16 and 32, the Derelict Factory, the Abandoned Sewers, Geno Dome, Death Peak, Mudbeast Den, the Mountain of Woe, Ocean Palace, the Blackbird, the Black Omen and the Lost Sanctum, nor the factory with its lasers off, nor the boss fights of the Sun Temple, Tyranno Lair, the Black Omen and the Lost Sanctum. The Dimensional Vortex is complete too, though only one view of the Planar Interstice was seen, not every screen of its big rooms, and not its fights. Next are Time's Eclipse and the Arena of the Ages. The full order, and how to capture and tag rooms on a PC without the
console, are in [MASTER_REFERENCE.md](MASTER_REFERENCE.md).

## Tagging lights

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

**Known problem:** while a text box is open at the top, torches in the rows just below it (30-93 of 248) give no light, and a
capture made then has no tiles there. Capture without a text box, or with the light lower in the picture.

## The file

One entry a line; `#` starts a comment line. A line not understood is left out and named in the log.

```
tile <hash, 16 hex digits> <4|8 bits per pixel> <texels, 16 hex digits> <kind> [loc=1c,2f]
light <name> [like=<kind>] [color=ffb060|auto] [shape=pool|shaft] [glow=] [pool=] [radius=] [flicker=] [speed=] [skew=] [dim=] [haze=] [reach=] [solid=]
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
| `flicker`, `speed` | 0-1, 0-20 | How much it flickers and how fast |
| `skew` | -2 to 2 | A shaft's slant: columns right per row down |
| `dim` | 0-1 | How far the room darkens around the light |
| `haze` | 0-1 | How much of the light shows in the air: a halo around a `pool`, rays in a `shaft`. Never in the flat dark outside a room |
| `reach` | 0.1-1 | How far the halo of a `pool` goes, as a share of `radius` |
| `solid` | 0-1 | How much the light keeps to what can be seen: at 1, as for `flame`, black stays black. Works only where the light is cast: with `pool=0` the bloom is not held back |

| Built-in kind | For |
|---|---|
| `flame` | Torches, candles, fireplaces |
| `lamp` | Lamp posts, lanterns |
| `litwindow` | A lit window seen from outside at night |
| `sunwindow` | Daylight coming in: a shaft below the window |
| `neon` | Screens, tubes, panels, in their own colour |
| `magic` | Save points, gates, in their own colour, pulsing |
