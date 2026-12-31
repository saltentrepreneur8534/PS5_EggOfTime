/* PS5_EggOfTime - HD-2D light map: which texels of which native DS tiles give off light, and how.
 *
 * A tile is known by the 64-bit FNV-1a hash of its native bytes (the key hd_pack.bin uses), so a tag holds for the
 * xBRZ picture and for any HD pack alike and lights.txt carries no game data. Nothing is guessed from brightness:
 * a texel no tag names never lights. The file's format: docs/LIGHTS.md. */
#pragma once

#include <stdint.h>

/* Tile numbers in the renderer's per-pixel sources (video.c hd_src, 24 bits) from here up are light map tiles, not
 * gfxmod ones. Above BUTTON_ART_TILES and GFXFONT_TILES. */
#define LM_SRC_BASE 0x800000u

/* The post-processor's mask texture, an atlas (native pixels). The sizes are VIDEO_LINE_MAX and VIDEO_ROWS_MAX. */
#define LM_W 504
#define LM_H 248
#define LM_ATLAS_H (LM_H * 2 + LM_H / 2)
/* rows 0..: the layer mask (R emissive layer, G relief, B UI); rows LM_H..: tagged light (RGB: tint * gain / 4);
 * (R 64: the room's layers, 255: light the DS blends in, LM_EFFECT: the same, and it lights what is around it;
 * A: how far the picture ripples there, LM_STILL: not at all, above: a liquid, below: heat or a gate, 127 steps of
 * LM_RIPPLE_MAX native pixels each way)
 * rows 2 * LM_H..: at half size, left the light falling on the scene (RGB: sqrt(light / 4)), right the light seen in
 * the air (RGB: sqrt(light); A: how much of the light here keeps off black). */

#define LM_STILL 128
#define LM_RIPPLE_MAX 1.5f
/* The mask's B where a translucent sprite, a shadow say, is on top: nothing ripples under it. Too little to be taken for
 * the interface (255). */
#define LM_UNDER_SPRITE 1u

enum { LM_TOOLS_OFF = 0, LM_TOOLS_SHOW = 1, LM_TOOLS_CAPTURE = 2 };

/* Loads lights.txt (install folder's, then the player's over it), and again when the player's file changes while
 * the light tools are on. Display thread. */
void lm_poll(const char *install_dir, const char *data_dir, int tools);

/* ---- the renderer (video.c) ---- */

/* At a frame's first line: 1 when this frame's pixels need their tiles. */
int lm_frame_start(void);
/* The light map's number for a tile (0: none), hd_n its gfxmod tile (0: none). Any render worker. Returns what the
 * pixel's source should name: hd_n when there is one. */
uint32_t lm_tile(const uint8_t *tile, int bpp8, uint32_t hd_n);
/* The light (1-254) of the texel a pixel's source names, or 0. */
int lm_light_at(uint32_t src);
/* 0 for a light (lm_light_at) of a kind that only ripples, as water does: its texels look as the room does. */
int lm_glows(int light);
/* The camera's move into this frame, in native pixels: the ripples stay with the water. */
void lm_scrolled(int dx, int dy);
int lm_capturing(void);
/* A finished frame while capturing: BGR555 comes from px (ABGR8888), over it party's non-zero pixels. */
void lm_capture_frame(const uint32_t *px, const uint32_t *src, const uint32_t *party_px, const uint32_t *party_src,
                      int w, int h, int stride_src, int camera_moved);
void lm_set_location(int loc);
void lm_set_battle(int on);

/* The reactive light: effects no tile tag can name (spells, techs, bosses' glows) light what is around them, through a
 * coarse grid of a fixed cost, apart from the tagged lights. The renderer marks their pixels LM_EFFECT, or, where they
 * are to look as the room does (no bloom), LM_EFFECT_PLAIN. */
#define LM_EFFECT 254
#define LM_EFFECT_PLAIN 253
enum {
    LM_REACT_BATTLE = 16, /* a fight: effect sprites, and the layers on the 512x512 maps only its effects use */
    LM_REACT_ROOM = 32,   /* a listed room: whatever the DS adds light for */
};
/* What gives reactive light this frame: LM_REACT_*, and in the low four bits the BGs that do so as they are. */
int lm_react(void);
int lm_location(void);

/* ---- the display ---- */

typedef struct LmFrame {
    const uint32_t *mask, *party_mask; /* w x h; the light in the alpha byte as 255 - light; party_mask may be NULL */
    const uint32_t *px, *party_px;     /* the pixels (ABGR8888) */
    int w, h;
    int party_dx, party_dy;            /* the party layer's place in the slid picture */
    uint64_t now_ns;
} LmFrame;
/* Builds the atlas (LM_W x LM_ATLAS_H). *ambient: the share of the scene's own light left (1: all). Returns the
 * number of lights. Display thread. */
int lm_build_atlas(const LmFrame *f, uint32_t *atlas, float *ambient);
/* Whether anything ripples in the atlas built last (if not, its mask's alpha means nothing), and how far the camera has
 * come so far. Display thread. */
int lm_ripples(float *x, float *y);
