/* PS5_EggOfTime - HD-2D light map (ps5_lightmap.h). Plain C, no Vulkan or game headers: tests run it on any host. */
#include "ps5_lightmap.h"

#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* The game's logger (runtime/main.c): klog and eggoftime.log. */
void rt_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

/* ---- lights.txt ---- */

enum { SHAPE_POOL, SHAPE_SHAFT };
enum { WAVE_FLAME, WAVE_PULSE, WAVE_HUM, WAVES };
static const char *const wave_names[WAVES] = {"flame", "pulse", "hum"};
typedef struct LmClass {
    char name[24];
    int shape;
    float color[3]; /* linear; negative: the texels' own */
    float glow, pool, radius, flicker, speed, skew;
    float dim;      /* how far a room with this light darkens around it, 0-1 */
    float haze;     /* the light seen in the air: a halo, or a shaft's rays */
    float reach;    /* how far a halo goes, as a share of the radius */
    float solid;    /* how much the light keeps to what can be seen: at 1 black stays black */
    int wave;       /* how its brightness moves (flicker()) */
    float ripple;   /* how far its texels sway as a liquid's surface, in native pixels */
    float shimmer;  /* how far they tremble; with ripple, the air over them does instead, as over lava */
} LmClass;
typedef struct LmTag { uint64_t texels; int32_t next; uint8_t light, nlocs; uint16_t locs[8]; } LmTag;
typedef struct LmTile { uint64_t hash; int32_t tag; uint8_t bpp8; } LmTile;
typedef struct LmRoom { int loc; float ambient; } LmRoom;
#define CLASS_MAX 254
typedef struct LmTable {
    LmClass cls[256];
    int ncls;
    LmTile *tiles; /* from 1 */
    LmTag *tags;
    uint32_t *slots, mask;
    int ntiles, tile_cap, ntags, tag_cap;
    LmRoom rooms[1024];
    int nrooms;
    int number;    /* of the load, from 1 */
} LmTable;

static _Atomic(LmTable *) table;
static LmTable *frame_table; /* the render thread's, for one frame */
static atomic_int location = -1, in_battle, tools_mode;

static const LmClass builtin[] = {
    /*  name       shape         colour (linear)          glow   pool  radius flick  speed skew  dim    haze   reach solid wave, ripple, shimmer */
    {"flame",     SHAPE_POOL,  {1.00f, 0.52f, 0.20f},     1.20f, 2.20f, 104, 0.20f, 1.0f, 0,     0.45f, 0.26f, 0.42f, 1, WAVE_FLAME, 0, 0},
    {"lamp",      SHAPE_POOL,  {1.00f, 0.66f, 0.30f},     1.30f, 1.50f,  84, 0.00f, 1.0f, 0,     0.35f, 0.34f, 1.00f, 0, WAVE_FLAME, 0, 0},
    {"litwindow", SHAPE_POOL,  {1.00f, 0.64f, 0.28f},     0.90f, 0.60f,  44, 0.00f, 1.0f, 0,     0.10f, 0.12f, 1.00f, 0, WAVE_FLAME, 0, 0},
    {"sunwindow", SHAPE_SHAFT, {1.00f, 0.90f, 0.68f},     0.06f, 1.00f, 110, 0.00f, 1.0f, 0.35f, 0.45f, 0.18f, 1.00f, 0, WAVE_FLAME, 0, 0},
    {"neon",      SHAPE_POOL,  {-1, -1, -1},              1.40f, 0.60f,  44, 0.04f, 3.0f, 0,     0.25f, 0.12f, 1.00f, 0, WAVE_HUM, 0, 0},
    {"magic",     SHAPE_POOL,  {-1, -1, -1},              1.60f, 0.90f,  64, 0.14f, 0.35f, 0,    0.25f, 0.20f, 1.00f, 0, WAVE_PULSE, 0, 0},
};

static uint64_t tile_hash(const uint8_t *t, int bpp8) { /* as gfx_mod.c */
    uint64_t h = 1469598103934665603ull ^ (uint64_t)bpp8;
    for (int i = 0; i < (bpp8 ? 64 : 32); i++) h = (h ^ t[i]) * 1099511628211ull;
    return h;
}

static int class_named(const LmTable *t, const char *name) {
    for (int i = 1; i <= t->ncls; i++) if (!strcmp(t->cls[i].name, name)) return i;
    return 0;
}

static int tile_index(const LmTable *t, uint64_t hash, int bpp8) {
    if (!t->slots) return 0;
    for (uint32_t s = (uint32_t)hash & t->mask;; s = (s + 1) & t->mask) {
        uint32_t n = t->slots[s];
        if (!n) return 0;
        if (t->tiles[n].hash == hash && t->tiles[n].bpp8 == bpp8) return (int)n;
    }
}

static int slot_tile(LmTable *t, int n) {
    if ((uint32_t)n * 2 >= t->mask) {
        uint32_t size = t->slots ? (t->mask + 1) * 2 : 1024;
        uint32_t *s = calloc(size, sizeof *s);
        if (!s) return 0;
        free(t->slots);
        t->slots = s, t->mask = size - 1;
        for (int i = 1; i < n; i++) {
            uint32_t k = (uint32_t)t->tiles[i].hash & t->mask;
            while (s[k]) k = (k + 1) & t->mask;
            s[k] = (uint32_t)i;
        }
    }
    uint32_t k = (uint32_t)t->tiles[n].hash & t->mask;
    while (t->slots[k]) k = (k + 1) & t->mask;
    t->slots[k] = (uint32_t)n;
    return 1;
}

static int add_tag(LmTable *t, uint64_t hash, int bpp8, LmTag tag) {
    int n = tile_index(t, hash, bpp8);
    if (!n) {
        if (t->ntiles + 2 > t->tile_cap) {
            int cap = t->tile_cap ? t->tile_cap * 2 : 256;
            LmTile *p = realloc(t->tiles, (size_t)cap * sizeof *p);
            if (!p) return 0;
            t->tiles = p, t->tile_cap = cap;
        }
        t->tiles[t->ntiles + 1] = (LmTile){hash, -1, (uint8_t)bpp8};
        if (!slot_tile(t, t->ntiles + 1)) return 0;
        n = ++t->ntiles;
    }
    if (t->ntags == t->tag_cap) {
        int cap = t->tag_cap ? t->tag_cap * 2 : 256;
        LmTag *p = realloc(t->tags, (size_t)cap * sizeof *p);
        if (!p) return 0;
        t->tags = p, t->tag_cap = cap;
    }
    tag.next = t->tiles[n].tag; /* the latest tag first: the player's file over the shipped one */
    t->tags[t->ntags] = tag;
    t->tiles[n].tag = t->ntags++;
    return 1;
}

static float srgb_lin(int v) { return powf((float)v / 255.0f, 2.2f); }

static float number(const char *s, float lo, float hi, int *bad) {
    char *end;
    float v = strtof(s, &end);
    if (end == s || *end || !(v >= lo && v <= hi)) { *bad = 1; return lo; }
    return v;
}

/* key=value words of a light or room line, or a tile's loc=. */
static int parse_line(LmTable *t, char *line) {
    char *save, *w = strtok_r(line, " \t\r\n", &save);
    int bad = 0;
    if (!w || *w == '#') return 1;
    if (!strcmp(w, "light")) {
        char *name = strtok_r(NULL, " \t\r\n", &save);
        if (!name || strlen(name) >= sizeof t->cls[0].name) return 0;
        int n = class_named(t, name);
        LmClass c = n ? t->cls[n] : t->cls[class_named(t, "lamp")];
        strcpy(c.name, name);
        while ((w = strtok_r(NULL, " \t\r\n", &save)) && *w != '#') {
            char *v = strchr(w, '=');
            if (!v) return 0;
            *v++ = 0;
            if (!strcmp(w, "like")) {
                int l = class_named(t, v);
                if (!l) return 0;
                c = t->cls[l];
                strcpy(c.name, name);
            } else if (!strcmp(w, "color")) {
                unsigned rgb;
                char tail;
                if (!strcmp(v, "auto")) c.color[0] = c.color[1] = c.color[2] = -1;
                else if (strlen(v) == 6 && sscanf(v, "%x%c", &rgb, &tail) == 1)
                    c.color[0] = srgb_lin(rgb >> 16 & 255), c.color[1] = srgb_lin(rgb >> 8 & 255), c.color[2] = srgb_lin(rgb & 255);
                else return 0;
            } else if (!strcmp(w, "shape")) {
                if (strcmp(v, "pool") && strcmp(v, "shaft")) return 0;
                c.shape = !strcmp(v, "shaft") ? SHAPE_SHAFT : SHAPE_POOL;
            } else if (!strcmp(w, "wave")) {
                int k = 0;
                while (k < WAVES && strcmp(v, wave_names[k])) k++;
                if (k == WAVES) return 0;
                c.wave = k;
            }
            else if (!strcmp(w, "glow")) c.glow = number(v, 0, 4, &bad);
            else if (!strcmp(w, "pool")) c.pool = number(v, 0, 4, &bad);
            else if (!strcmp(w, "radius")) c.radius = number(v, 4, 300, &bad);
            else if (!strcmp(w, "flicker")) c.flicker = number(v, 0, 1, &bad);
            else if (!strcmp(w, "speed")) c.speed = number(v, 0, 20, &bad);
            else if (!strcmp(w, "skew")) c.skew = number(v, -2, 2, &bad);
            else if (!strcmp(w, "dim")) c.dim = number(v, 0, 1, &bad);
            else if (!strcmp(w, "haze")) c.haze = number(v, 0, 1, &bad);
            else if (!strcmp(w, "reach")) c.reach = number(v, 0.1f, 1, &bad);
            else if (!strcmp(w, "solid")) c.solid = number(v, 0, 1, &bad);
            else if (!strcmp(w, "ripple")) c.ripple = number(v, 0, LM_RIPPLE_MAX, &bad);
            else if (!strcmp(w, "shimmer")) c.shimmer = number(v, 0, LM_RIPPLE_MAX, &bad);
            else return 0;
            if (bad) return 0;
        }
        if (!n) {
            if (t->ncls == CLASS_MAX) return 0;
            n = ++t->ncls;
        }
        t->cls[n] = c;
        return 1;
    }
    if (!strcmp(w, "room")) {
        char *loc = strtok_r(NULL, " \t\r\n", &save), *a = strtok_r(NULL, " \t\r\n", &save);
        if (!loc || !a || strncmp(a, "ambient=", 8) || t->nrooms == 1024) return 0;
        LmRoom r = {(int)strtol(loc, NULL, 16), number(a + 8, 0.2f, 1, &bad)};
        if (bad) return 0;
        t->rooms[t->nrooms++] = r;
        return 1;
    }
    if (!strcmp(w, "tile")) {
        char *hash = strtok_r(NULL, " \t\r\n", &save), *bpp = strtok_r(NULL, " \t\r\n", &save),
             *texels = strtok_r(NULL, " \t\r\n", &save), *name = strtok_r(NULL, " \t\r\n", &save),
             *loc = strtok_r(NULL, " \t\r\n", &save), *end;
        if (!hash || !bpp || !texels || !name || strlen(hash) != 16 || strlen(texels) != 16) return 0;
        if (strcmp(bpp, "4") && strcmp(bpp, "8")) return 0;
        LmTag tag = {0};
        uint64_t h = strtoull(hash, &end, 16);
        if (*end) return 0;
        tag.texels = strtoull(texels, &end, 16);
        if (*end) return 0;
        tag.light = (uint8_t)class_named(t, name);
        if (!tag.light) return 0;
        if (loc && *loc != '#') {
            if (strncmp(loc, "loc=", 4)) return 0;
            for (char *p = loc + 4; *p; p = *end ? end + 1 : end) {
                long l = strtol(p, &end, 16);
                if (end == p || (*end && *end != ',') || tag.nlocs == 8) return 0;
                tag.locs[tag.nlocs++] = (uint16_t)l;
            }
            if (!tag.nlocs) return 0;
        }
        return add_tag(t, h, bpp[0] == '8', tag);
    }
    return 0;
}

static void load_file(LmTable *t, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return;
    char line[512];
    int n = 0, bad = 0;
    while (fgets(line, sizeof line, f)) {
        n++;
        if (parse_line(t, line)) continue;
        if (bad++ < 8) rt_log("lights: %s:%d not understood, left out", path, n);
    }
    fclose(f);
    rt_log("lights: %s: %d tiles, %d tags, %d kinds%s", path, t->ntiles, t->ntags, t->ncls, bad ? " (some lines left out)" : "");
}

static LmTable *load_tables(const char *install_dir, const char *user) {
    LmTable *t = calloc(1, sizeof *t);
    if (!t) return NULL;
    for (size_t i = 0; i < sizeof builtin / sizeof *builtin; i++) t->cls[++t->ncls] = builtin[i];
    char path[1100];
    snprintf(path, sizeof path, "%slights.txt", install_dir);
    load_file(t, path);
    load_file(t, user);
    return t;
}

static void free_table(LmTable *t) {
    if (!t) return;
    free(t->tiles), free(t->tags), free(t->slots), free(t);
}

static char capture_dir[1100];

void lm_poll(const char *install_dir, const char *data_dir, int tools) {
    static LmTable *old;
    static int64_t stamp = -2;
    static int count, was = -1;
    atomic_store(&tools_mode, tools);
    if (!capture_dir[0]) snprintf(capture_dir, sizeof capture_dir, "%slight_captures", data_dir);
    if (stamp != -2 && (!tools || (tools == was && ++count % 90))) { was = tools; return; }
    was = tools;
    char path[1100];
    struct stat st;
    snprintf(path, sizeof path, "%smods/lights/lights.txt", data_dir);
    int64_t now = stat(path, &st) ? -1 : (int64_t)st.st_mtime * 1000003 + (int64_t)st.st_size;
    if (now == stamp) return;
    stamp = now;
    LmTable *t = load_tables(install_dir, path);
    if (!t) return;
    static int loads;
    t->number = ++loads;
    LmTable *prev = atomic_exchange(&table, t);
    free_table(old); /* the one before last: no frame still reads it, reloads being over a second apart */
    old = prev;
}

void lm_set_location(int loc) { atomic_store(&location, loc); }
int lm_location(void) { return atomic_load(&location); }
void lm_set_battle(int on) { atomic_store(&in_battle, on); }

/* Rooms whose own effects light them outside a fight too. Only these: elsewhere the same blending draws sun shafts,
 * fog and mist, which light nothing. bgs: layers that shine without blending; over: a glow that fills the picture
 * (Lavos's rippling space) is meant, at this strength, not a flash to be held back. */
static const struct { int16_t loc; uint8_t bgs; float over; } react_rooms[] = {
    {0x008, 0, 0}, {0x055, 0, 0},                      /* the Telepods' warp */
    {0x060, 0, 0},                                     /* the Black Omen's violet glow */
    {0x14B, 0, 0}, {0x19F, 0, 0}, {0x1A6, 0, 0.35f},   /* the Mammon Machine */
    {0x1A7, 0, 0.35f}, {0x1D3, 0, 0.35f}, {0x1DB, 0, 0.35f}, {0x1DF, 0, 0.35f}, /* Lavos */
    {0x250, 1 << 2 | 1 << 3, 0.35f},                   /* the Dream Devourer */
};
static int react_room(int loc) {
    for (int i = 0; i < (int)(sizeof react_rooms / sizeof *react_rooms); i++) if (react_rooms[i].loc == loc) return i;
    return -1;
}

int lm_react(void) {
    int i = react_room(atomic_load(&location));
    return (atomic_load(&in_battle) ? LM_REACT_BATTLE : 0) | (i >= 0 ? LM_REACT_ROOM | react_rooms[i].bgs : 0);
}

/* ---- the renderer's tiles ---- */

#define CAP_BASE 0x400000u /* tile numbers of a capture's own table */
#define CAP_TILES 0x10000
typedef struct CapTile { uint64_t hash; int32_t tagged; uint8_t bpp8; } CapTile;
static CapTile *cap_tiles;
static uint32_t *cap_slots;
static int cap_count;
static pthread_mutex_t cap_lock = PTHREAD_MUTEX_INITIALIZER;
static int capturing; /* this frame; render thread, read by its workers */

/* HD tiles that are light map tiles too: gfxmod number << 32 | light map number. */
#define BOUND_SLOTS 0x10000u
static _Atomic uint64_t bound[BOUND_SLOTS];
static int bound_for, bound_cap;

static void bind_hd(uint32_t hd_n, uint32_t n) {
    uint64_t v = (uint64_t)hd_n << 32 | n;
    for (uint32_t s = hd_n * 2654435761u >> 16, i = 0; i < 64; i++, s = (s + 1) & (BOUND_SLOTS - 1)) {
        uint64_t have = atomic_load_explicit(&bound[s], memory_order_relaxed);
        if (have == v) return;
        if (!have && atomic_compare_exchange_strong(&bound[s], &have, v)) return;
        if (have >> 32 == hd_n) { atomic_store(&bound[s], v); return; }
    }
}

static uint32_t bound_to(uint32_t hd_n) {
    for (uint32_t s = hd_n * 2654435761u >> 16, i = 0; i < 64; i++, s = (s + 1) & (BOUND_SLOTS - 1)) {
        uint64_t have = atomic_load_explicit(&bound[s], memory_order_relaxed);
        if (!have) return 0;
        if (have >> 32 == hd_n) return (uint32_t)have;
    }
    return 0;
}

static uint32_t capture_tile(uint64_t hash, int bpp8, int tagged) {
    uint32_t n = 0;
    pthread_mutex_lock(&cap_lock);
    for (uint32_t s = (uint32_t)hash & (CAP_TILES * 2 - 1);; s = (s + 1) & (CAP_TILES * 2 - 1)) {
        n = cap_slots[s];
        if (n && cap_tiles[n].hash == hash && cap_tiles[n].bpp8 == bpp8) break;
        if (n) continue;
        if (cap_count + 1 >= CAP_TILES) break;
        n = (uint32_t)++cap_count;
        cap_tiles[n] = (CapTile){hash, tagged, (uint8_t)bpp8};
        cap_slots[s] = n;
        break;
    }
    pthread_mutex_unlock(&cap_lock);
    return n ? CAP_BASE + n : 0;
}

uint32_t lm_tile(const uint8_t *tile, int bpp8, uint32_t hd_n) {
    if (!frame_table || (!frame_table->ntiles && !capturing)) return hd_n;
    uint64_t h = tile_hash(tile, bpp8 != 0);
    uint32_t n = (uint32_t)tile_index(frame_table, h, bpp8 != 0);
    if (capturing) n = capture_tile(h, bpp8 != 0, (int)n);
    if (!n) return hd_n;
    if (!hd_n) return LM_SRC_BASE + n;
    bind_hd(hd_n, n);
    return hd_n;
}

int lm_light_at(uint32_t src) {
    if (!src || !frame_table) return 0;
    uint32_t n = src >> 8;
    n = n >= LM_SRC_BASE ? n - LM_SRC_BASE : bound_to(n);
    if (n >= CAP_BASE) n = capturing ? (uint32_t)cap_tiles[n - CAP_BASE].tagged : 0;
    if (!n || n > (uint32_t)frame_table->ntiles) return 0;
    int bit = (int)((src >> 2 & 7) * 8 + (src >> 5 & 7)), loc = atomic_load_explicit(&location, memory_order_relaxed);
    for (int32_t i = frame_table->tiles[n].tag; i >= 0; i = frame_table->tags[i].next) {
        const LmTag *g = &frame_table->tags[i];
        if (!(g->texels >> bit & 1)) continue;
        int here = !g->nlocs;
        for (int k = 0; k < g->nlocs; k++) here |= g->locs[k] == loc;
        if (here) return g->light;
    }
    return 0;
}

/* A kind that gives light of any sort, or one that says there is none (unlit). Not one that only ripples. */
static int glows(const LmClass *c) {
    return c->glow > 0 || c->pool > 0 || c->haze > 0 || c->dim > 0 || (c->ripple <= 0 && c->shimmer <= 0);
}
int lm_glows(int light) { return !frame_table || light > frame_table->ncls || glows(&frame_table->cls[light]); }

static atomic_int scroll_x, scroll_y;
void lm_scrolled(int dx, int dy) { atomic_fetch_add(&scroll_x, dx), atomic_fetch_add(&scroll_y, dy); }

/* ---- captures, for tools/light_tagger.html ----
 * CAP_SHOTS pictures CAP_EVERY frames apart (an animated flame's frames are tiles of their own) with the camera
 * still, each pixel with its tile. The file, little-endian: "EGGLCAP1", u32 location, width, height, pictures,
 * tiles; the tiles from number 1 (u64 hash, u32 bits per pixel, u32 0); then each picture's rows: u8 0 (as in the
 * picture before) or 1 and width x u16 BGR555, width x u32 (tile << 8 | texel x << 5 | texel y << 2 | sprite). */

#define CAP_SHOTS 8
#define CAP_EVERY 6
#define CAP_FILES 200
static uint16_t *shot_px;
static uint32_t *shot_src;
static int shots, shot_w, shot_h, shot_loc, cap_wait = 90, cap_seen_loc = -2, cap_moved, cap_files;

int lm_capturing(void) { return capturing; }

int lm_frame_start(void) {
    frame_table = atomic_load(&table);
    int want = atomic_load(&tools_mode) == LM_TOOLS_CAPTURE && cap_files < CAP_FILES;
    if (want && !cap_tiles) {
        cap_tiles = malloc(CAP_TILES * sizeof *cap_tiles);
        cap_slots = malloc(CAP_TILES * 2 * sizeof *cap_slots);
        shot_px = malloc((size_t)CAP_SHOTS * LM_W * LM_H * 2);
        shot_src = malloc((size_t)CAP_SHOTS * LM_W * LM_H * 4);
        if (!cap_tiles || !cap_slots || !shot_px || !shot_src) {
            rt_log("lights: no memory for captures");
            free(cap_tiles), free(cap_slots), free(shot_px), free(shot_src);
            cap_tiles = NULL, cap_slots = NULL, shot_px = NULL, shot_src = NULL;
            want = 0, cap_files = CAP_FILES;
        }
    }
    if (want) { /* the location changed: wait for its fade; then again when the camera has moved on */
        int loc = atomic_load(&location);
        if (loc != cap_seen_loc) cap_seen_loc = loc, cap_wait = 90, cap_moved = 64, shots = 0;
        if (cap_wait > 0) cap_wait--;
    }
    int was = capturing;
    capturing = want && !cap_wait && cap_moved >= 64;
    if (capturing && (!was || !shots)) {
        cap_count = 0;
        memset(cap_slots, 0, CAP_TILES * 2 * sizeof *cap_slots);
        shots = 0;
    }
    int number = frame_table ? frame_table->number : 0;
    if (bound_for != number || bound_cap != capturing || (capturing && !cap_count)) {
        for (uint32_t i = 0; i < BOUND_SLOTS; i++) atomic_store_explicit(&bound[i], 0, memory_order_relaxed);
        bound_for = number, bound_cap = capturing;
    }
    return capturing || (frame_table && frame_table->ntiles);
}

static void put32(FILE *f, uint32_t v) { fwrite(&v, 4, 1, f); }

static void write_capture(void) {
    static int number;
    char path[1200];
    struct stat st;
    mkdir(capture_dir, 0777);
    do snprintf(path, sizeof path, "%s/loc%03x_%03d.elc", capture_dir, (unsigned)shot_loc & 0xFFFu, number++);
    while (!stat(path, &st));
    FILE *f = fopen(path, "wb");
    if (!f) { rt_log("lights: cannot write %s", path); cap_files = CAP_FILES; return; }
    fwrite("EGGLCAP1", 8, 1, f);
    put32(f, (uint32_t)shot_loc), put32(f, (uint32_t)shot_w), put32(f, (uint32_t)shot_h), put32(f, CAP_SHOTS);
    put32(f, (uint32_t)cap_count);
    for (int i = 1; i <= cap_count; i++) {
        fwrite(&cap_tiles[i].hash, 8, 1, f);
        put32(f, cap_tiles[i].bpp8 ? 8 : 4), put32(f, 0);
    }
    size_t n = (size_t)shot_w * (size_t)shot_h, row = (size_t)shot_w;
    for (int s = 0; s < CAP_SHOTS; s++) {
        for (int y = 0; y < shot_h; y++) {
            const uint16_t *px = shot_px + (size_t)s * n + (size_t)y * row;
            const uint32_t *src = shot_src + (size_t)s * n + (size_t)y * row;
            int raw = !s || memcmp(px, px - n, row * 2) || memcmp(src, src - n, row * 4);
            fputc(raw, f);
            if (raw) fwrite(px, 2, row, f), fwrite(src, 4, row, f);
        }
    }
    int ok = !ferror(f);
    if (fclose(f)) ok = 0;
    rt_log("lights: capture %s%s", path, ok ? "" : " failed");
    cap_files = ok ? cap_files + 1 : CAP_FILES;
}

void lm_capture_frame(const uint32_t *px, const uint32_t *src, const uint32_t *party_px, const uint32_t *party_src,
                      int w, int h, int stride_src, int camera_moved) {
    static int since;
    cap_moved += camera_moved;
    if (!capturing) return;
    if (w > LM_W || h > LM_H) return;
    if (camera_moved || (shots && (w != shot_w || h != shot_h))) { shots = 0, cap_wait = 20; return; }
    if (shots && ++since < CAP_EVERY) return;
    since = 0, shot_w = w, shot_h = h, shot_loc = cap_seen_loc;
    size_t base = (size_t)shots * (size_t)w * (size_t)h;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            size_t i = (size_t)y * (size_t)w + (size_t)x;
            uint32_t c = px[i], s = src[y * stride_src + x];
            if (party_px && party_px[i]) c = party_px[i], s = party_src[y * stride_src + x];
            uint32_t n = s >> 8;
            n = n >= LM_SRC_BASE ? n - LM_SRC_BASE : n ? bound_to(n) : 0;
            shot_px[base + i] = (uint16_t)((c >> 3 & 31) | (c >> 11 & 31) << 5 | (c >> 19 & 31) << 10);
            shot_src[base + i] = n > CAP_BASE ? (n - CAP_BASE) << 8 | (s & 0xFDu) : 0;
        }
    }
    if (++shots < CAP_SHOTS) return;
    write_capture();
    shots = 0, cap_moved = 0, cap_wait = 120;
}

/* ---- the display's atlas ---- */

#define CELL 4
#define CELLS_W ((LM_W + CELL - 1) / CELL)
#define CELLS_H ((LM_H + CELL - 1) / CELL)
#define LIGHTS_MAX 64
typedef struct Cell { int light, n, sx, sy, x0, y0, x1, y1; float col[3]; } Cell;
typedef struct Light { int light, seen, found; float x, y, hw, hh, col[3], level; uint32_t seed; } Light;

static Light lit[LIGHTS_MAX];
static int nlit;
static int16_t cell_light[CELLS_W * CELLS_H]; /* this frame: the light (lit[]) a cell's texels belong to, or -1 */

static float lin8(uint32_t v) {
    static float t[256];
    if (t[255] == 0) for (int i = 0; i < 256; i++) t[i] = srgb_lin(i);
    return t[v & 255];
}

/* Joins cell i's neighbours of the same light into c (cells emptied as they are taken, and named n in cell_light). */
static void grow(Cell *cells, int first, Cell *c, int n) {
    static int stack[CELLS_W * CELLS_H];
    int top = 0;
    *c = cells[first];
    cells[first].n = 0;
    cell_light[first] = (int16_t)n;
    stack[top++] = first;
    while (top) {
        int i = stack[--top], cx = i % CELLS_W, cy = i / CELLS_W;
        for (int y = cy > 0 ? cy - 1 : 0; y <= cy + 1 && y < CELLS_H; y++) {
            for (int x = cx > 0 ? cx - 1 : 0; x <= cx + 1 && x < CELLS_W; x++) {
                Cell *o = &cells[y * CELLS_W + x];
                if (!o->n || o->light != c->light) continue;
                c->n += o->n, c->sx += o->sx, c->sy += o->sy;
                if (o->x0 < c->x0) c->x0 = o->x0;
                if (o->y0 < c->y0) c->y0 = o->y0;
                if (o->x1 > c->x1) c->x1 = o->x1;
                if (o->y1 > c->y1) c->y1 = o->y1;
                for (int k = 0; k < 3; k++) c->col[k] += o->col[k];
                o->n = 0;
                cell_light[y * CELLS_W + x] = (int16_t)n;
                stack[top++] = y * CELLS_W + x;
            }
        }
    }
}

/* The lights shown follow the ones found: a flame's frames differ in shape, a lamp half off the screen loses its
 * middle, and neither may make its light jump. They come and go over a few frames. */
static void track(Cell *cells, float dt) {
    Light found[LIGHTS_MAX];
    int n = 0, match[LIGHTS_MAX];
    static uint32_t births;
    memset(cell_light, -1, sizeof cell_light);
    for (int i = 0; i < CELLS_W * CELLS_H && n < LIGHTS_MAX; i++) {
        if (!cells[i].n) continue;
        Cell c;
        grow(cells, i, &c, n);
        Light l = {.light = c.light, .x = (float)(c.x0 + c.x1) * 0.5f, .y = (float)(c.y0 + c.y1) * 0.5f,
                   .hw = (float)(c.x1 - c.x0 + 1) * 0.5f, .hh = (float)(c.y1 - c.y0 + 1) * 0.5f};
        for (int k = 0; k < 3; k++) l.col[k] = c.col[k] / (float)c.n;
        found[n++] = l;
    }
    float mx = 0, my = 0;
    int pairs = 0;
    for (int i = 0; i < nlit; i++) lit[i].seen = 0, lit[i].found = -1;
    for (int i = 0; i < n; i++) {
        float best = 18 * 18;
        match[i] = -1;
        for (int j = 0; j < nlit; j++) {
            float dx = found[i].x - lit[j].x, dy = found[i].y - lit[j].y, d = dx * dx + dy * dy;
            if (!lit[j].seen && lit[j].light == found[i].light && d < best) best = d, match[i] = j;
        }
        if (match[i] >= 0) lit[match[i]].seen = 1, mx += found[i].x - lit[match[i]].x, my += found[i].y - lit[match[i]].y, pairs++;
    }
    if (pairs) mx /= (float)pairs, my /= (float)pairs;
    float soft = 1 - expf(-dt * 9), fade = dt * 6;
    for (int j = 0; j < nlit; j++) {
        lit[j].x += mx, lit[j].y += my; /* the camera's move, which all share */
        if (!lit[j].seen) lit[j].level -= fade;
    }
    for (int i = 0; i < n; i++) {
        if (match[i] < 0) {
            if (nlit == LIGHTS_MAX) continue;
            found[i].seen = 1, found[i].level = 0;
            found[i].seed = ++births * 2654435761u; /* no two alike: each light has a time of its own */
            lit[match[i] = nlit++] = found[i];
        }
        Light *l = &lit[match[i]];
        l->found = i;
        l->x += (found[i].x - l->x) * soft, l->y += (found[i].y - l->y) * soft;
        l->hw += (found[i].hw - l->hw) * soft, l->hh += (found[i].hh - l->hh) * soft;
        for (int k = 0; k < 3; k++) l->col[k] += (found[i].col[k] - l->col[k]) * soft;
        l->level = fminf(1, l->level + fade);
    }
    int kept = 0;
    for (int j = 0; j < nlit; j++) if (lit[j].level > 0) lit[kept++] = lit[j];
    nlit = kept;
    int16_t at[LIGHTS_MAX]; /* cell_light from the lights found to their places in lit[] */
    memset(at, -1, sizeof at);
    for (int j = 0; j < nlit; j++) if (lit[j].found >= 0) at[lit[j].found] = (int16_t)j;
    for (int i = 0; i < CELLS_W * CELLS_H; i++) if (cell_light[i] >= 0) cell_light[i] = at[cell_light[i]];
}

static float smooth01(float v) { v = v < 0 ? 0 : v > 1 ? 1 : v; return v * v * (3 - 2 * v); }

/* Smooth noise, -1 to 1: a new value each whole x, by the light's seed. */
static float noise(uint32_t seed, double x) {
    double cell = floor(x);
    float v[2];
    for (int i = 0; i < 2; i++) {
        uint32_t h = seed ^ (uint32_t)((int64_t)cell + i) * 0x9E3779B1u;
        h = (h ^ h >> 15) * 0x2C1B3C6Du, h = (h ^ h >> 12) * 0x297A2D39u, h ^= h >> 15;
        v[i] = (float)(h >> 8) / 8388608.0f - 1;
    }
    return v[0] + (v[1] - v[0]) * smooth01((float)(x - cell));
}

/* A light's brightness at time t (seconds), about 1. Never a plain repeating wave, and no two lights in step.
 * flame: slow swells, quick licks over them, now and then a short sinking; pulse: a long breath, never quite even;
 * hum: a fine shiver, now and then a dip, as of a worn tube. */
static float flicker(const LmClass *c, uint32_t seed, double t) {
    if (c->flicker <= 0) return 1;
    double s = t * c->speed * (0.9 + 0.2 * (double)(seed >> 24) / 255) + (double)(seed >> 8 & 0xFFF);
    float v;
    if (c->wave == WAVE_PULSE) {
        v = 0.55f * sinf((float)fmod(s * 0.9, 1) * 6.2832f + 0.9f * noise(seed, s * 0.45)) + 0.25f * noise(seed + 1, s * 2.1);
    } else if (c->wave == WAVE_HUM) {
        v = 0.45f * noise(seed, s * 5.3) + 0.45f * noise(seed + 1, s * 1.1) - 0.7f * smooth01((noise(seed + 2, s * 0.5) - 0.75f) * 5);
    } else {
        v = 0.60f * noise(seed, s * 1.6) + 0.45f * noise(seed + 1, s * 4.3) + 0.28f * noise(seed + 2, s * 9.5)
          - 0.55f * smooth01((noise(seed + 3, s * 0.7) - 0.55f) * 2.5f) + 0.06f;
    }
    return 1 + c->flicker * 0.8f * fmaxf(-1.2f, fminf(1, v));
}

/* The tagged texels' part of the atlas for a kind at this brightness: the texels' own colour, leaning to the light's. */
static uint32_t glow_texel(const LmClass *c, float flick) {
    float g = c->glow * flick / 4 * 255, top = 1;
    uint32_t p = 0xFF000000u;
    if (c->color[0] >= 0) top = fmaxf(c->color[0], fmaxf(c->color[1], c->color[2]));
    for (int k = 0; k < 3; k++) {
        float v = c->color[0] < 0 || top <= 0 ? 1 : 0.55f + 0.45f * c->color[k] / top;
        p |= (uint32_t)fminf(255, g * v + 0.5f) << (8 * k);
    }
    return p;
}

#define POOL_W (LM_W / 2)
#define POOL_H (LM_H / 2)
static float pool[POOL_H][POOL_W][3], haze[POOL_H][POOL_W][3], solid[POOL_H][POOL_W];

static void light_pool(const Light *l, const LmClass *c, float flick) {
    float peak = fmaxf(l->col[0], fmaxf(l->col[1], l->col[2])), rgb[3], tint[3];
    if (peak < 0.004f) return;
    /* A fade to black takes the lamp's texels with it, and so its light. */
    float amount = l->level * flick * fminf(1, peak * 2.5f);
    for (int k = 0; k < 3; k++) rgb[k] = amount * (c->color[0] < 0 ? l->col[k] / peak : c->color[k]), tint[k] = 0;
    for (int k = 0; k < 3 && amount > 0; k++) tint[k] = amount * powf(rgb[k] / amount, 2.0f); /* air takes a deeper colour */
    float r = c->radius, x0, x1, y0, y1, cy = l->y;
    if (c->shape == SHAPE_SHAFT) {
        float lean = c->skew * r;
        x0 = l->x - l->hw - r * 0.3f + fminf(0, lean), x1 = l->x + l->hw + r * 0.3f + fmaxf(0, lean);
        y0 = l->y - l->hh - 4, y1 = l->y + l->hh + r;
    } else {
        cy += r * 0.12f; /* on the floor under it more than on the wall over it */
        x0 = l->x - l->hw - r, x1 = l->x + l->hw + r, y0 = cy - l->hh - r * 0.85f, y1 = cy + l->hh + r * 0.85f;
    }
    int ix0 = (int)fmaxf(0, x0 / 2), ix1 = (int)fminf(POOL_W - 1, x1 / 2 + 1);
    int iy0 = (int)fmaxf(0, y0 / 2), iy1 = (int)fminf(POOL_H - 1, y1 / 2 + 1);
    for (int y = iy0; y <= iy1; y++) {
        for (int x = ix0; x <= ix1; x++) {
            float px = (float)x * 2 + 0.5f, py = (float)y * 2 + 0.5f, v, air;
            if (c->shape == SHAPE_SHAFT) {
                float d = (py - (l->y - l->hh)) / (l->hh * 2 + r);
                if (d >= 1) continue;
                float below = smooth01((py - l->y) / (l->hh + 6));
                float along = fmaxf(0, d), mid = l->x + c->skew * fmaxf(0, py - l->y);
                float half = l->hw + r * 0.12f * along, edge = 3 + r * 0.14f * along;
                v = smooth01((half + edge - fabsf(px - mid)) / (2 * edge)) * (1 - along) * smooth01((py - l->y + l->hh + 4) / 8);
                /* Its rays part behind the window's middle bar and start under the panes, which stay clear. */
                float u = (px - mid) / (half + edge);
                air = v * (0.72f - 0.28f * cosf(u * 6.2832f)) * (0.88f + 0.12f * cosf(u * 23)) * below;
                v *= 0.4f + 0.6f * below;
            } else { /* from the light's box, so a long tube lights along its length */
                float dx = fmaxf(0, fabsf(px - l->x) - l->hw) / r, dy = fmaxf(0, fabsf(py - cy) - l->hh) / (r * 0.85f);
                float q = 1 - (dx * dx + dy * dy);
                if (q <= 0) continue;
                v = q * q;
                float near = fmaxf(0, 1 - (1 - q) / (c->reach * c->reach));
                air = near * near / (1 + 22 * (1 - near)); /* bright close by, thin before its edge */
            }
            for (int k = 0; k < 3; k++) pool[y][x][k] += rgb[k] * c->pool * v, haze[y][x][k] += tint[k] * c->haze * air;
            solid[y][x] += (rgb[0] + rgb[1] + rgb[2]) * c->pool * v * c->solid;
        }
    }
}

/* How much of the room is at each half-size pixel: the flat dark around a room has no air for light to show in.
 * Judged by each pixel's neighbours alone, so that it moves with the camera. */
#define AIR_BLUR 4
static float air_in[POOL_H][POOL_W];
static int is_void(const LmFrame *f, int w, int h, int x, int y) {
    if (x >= w || y >= h) return 1;
    const uint32_t *row = f->px + y * f->w;
    uint32_t c = row[x] & 0xFFFFFFu;
    if ((c & 255) > 40 || (c >> 8 & 255) > 40 || (c >> 16) > 40) return 0;
    int l = x < 2 ? 0 : x - 2, r = x + 2 >= w ? w - 1 : x + 2, u = y < 2 ? 0 : y - 2, d = y + 2 >= h ? h - 1 : y + 2;
    return (row[l] & 0xFFFFFFu) == c && (row[r] & 0xFFFFFFu) == c &&
           (f->px[u * f->w + x] & 0xFFFFFFu) == c && (f->px[d * f->w + x] & 0xFFFFFFu) == c;
}

static void find_air(const LmFrame *f, int w, int h) {
    static uint8_t in[POOL_H][POOL_W], row[POOL_H][POOL_W];
    const float n = (2 * AIR_BLUR + 1) * (2 * AIR_BLUR + 1);
    for (int y = 0; y < POOL_H; y++) {
        for (int x = 0; x < POOL_W; x++) in[y][x] = !is_void(f, w, h, x * 2, y * 2);
        int s = in[y][0] * AIR_BLUR; /* a running sum, the edges repeated */
        for (int x = 0; x <= AIR_BLUR; x++) s += in[y][x];
        for (int x = 0; x < POOL_W; x++) {
            row[y][x] = (uint8_t)s;
            s += in[y][x + AIR_BLUR + 1 < POOL_W ? x + AIR_BLUR + 1 : POOL_W - 1] - in[y][x > AIR_BLUR ? x - AIR_BLUR : 0];
        }
    }
    static int sum[POOL_W];
    for (int x = 0; x < POOL_W; x++) {
        sum[x] = row[0][x] * AIR_BLUR;
        for (int y = 0; y <= AIR_BLUR; y++) sum[x] += row[y][x];
    }
    for (int y = 0; y < POOL_H; y++) {
        const uint8_t *add = row[y + AIR_BLUR + 1 < POOL_H ? y + AIR_BLUR + 1 : POOL_H - 1], *sub = row[y > AIR_BLUR ? y - AIR_BLUR : 0];
        for (int x = 0; x < POOL_W; x++) {
            air_in[y][x] = smooth01(((float)sum[x] / n - 0.5f) * 2.5f);
            sum[x] += add[x] - sub[x];
        }
    }
}

/* ---- the reactive light ---- */

#define RG 8 /* a grid cell, in pixels */
#define RG_W (LM_W / RG)
#define RG_H (LM_H / RG)
static float rg_in[RG_H][RG_W][3], rg_light[RG_H][RG_W][3]; /* the effects' light this frame, and as spread and smoothed */

/* One pass of a box blur of 2 * r + 1 cells over n cells, stride floats apart; past the edges it is dark. */
static void box_blur(float *p, int n, int stride, int r) {
    float in[RG_W], sum = 0, k = 1.0f / (float)(2 * r + 1);
    for (int i = 0; i < n; i++) in[i] = p[i * stride];
    for (int i = 0; i < r && i < n; i++) sum += in[i];
    for (int i = 0; i < n; i++) {
        if (i + r < n) sum += in[i + r];
        p[i * stride] = sum * k;
        if (i >= r) sum -= in[i - r];
    }
}
static void spread(float g[RG_H][RG_W][3], int r) { /* two boxes: a tent, near enough round */
    for (int pass = 0; pass < 2; pass++) {
        for (int k = 0; k < 3; k++) {
            for (int y = 0; y < RG_H; y++) box_blur(&g[y][0][k], RG_W, 3, r);
            for (int x = 0; x < RG_W; x++) box_blur(&g[0][x][k], RG_H, RG_W * 3, r);
        }
    }
}

static float peak8(uint32_t c) { return fmaxf(lin8(c), fmaxf(lin8(c >> 8), lin8(c >> 16))); }

/* Spreads rg_in (n effect pixels in a picture of w x h) into rg_light. Returns 1 while there is any light. */
static int react_grid(const LmFrame *f, int n, int w, int h, int loc, float dt) {
    static float near[RG_H][RG_W][3], wide[RG_H][RG_W][3];
    static int alive;
    if (!n && !alive) return 0;
    float mean[3] = {0}, hold = 0;
    if (n) {
        for (int y = 0; y < RG_H; y++) for (int x = 0; x < RG_W; x++) for (int k = 0; k < 3; k++)
            mean[k] += rg_in[y][x][k], rg_in[y][x][k] /= RG * RG;
        /* A flash that takes the picture lights nothing further, and a white one is held back sooner. */
        float hi = fmaxf(mean[0], fmaxf(mean[1], mean[2])), lo = fminf(mean[0], fminf(mean[1], mean[2]));
        float cover = (float)n / (float)(w * h), white = hi > 0 ? smooth01((lo / hi - 0.45f) * 2.5f) : 0;
        int room = react_room(loc);
        hold = 1 - smooth01((cover * (1 + 1.2f * white) - 0.30f) / 0.35f);
        if (room >= 0) hold = fmaxf(hold, react_rooms[room].over);
        /* Nor does anything light a picture that is itself fading to white. */
        float bright = 0;
        int seen = 0;
        for (int y = RG / 2; y < h; y += RG) for (int x = RG / 2; x < w; x += RG) bright += peak8(f->px[y * f->w + x]), seen++;
        hold *= 1 - smooth01((bright / (float)seen - 0.22f) / 0.26f);
    }
    memcpy(near, rg_in, sizeof near), memcpy(wide, rg_in, sizeof wide);
    if (n) spread(near, 2), spread(wide, 6);
    float up = 1 - expf(-dt * 28), down = 1 - expf(-dt * 9), left = 0; /* quick to flare, slower to go: no strobing */
    for (int y = 0; y < RG_H; y++) {
        for (int x = 0; x < RG_W; x++) {
            float e[3], top = 0;
            for (int k = 0; k < 3; k++) e[k] = near[y][x][k] * 0.8f + wide[y][x][k] * 1.6f, top = fmaxf(top, e[k]);
            for (int k = 0; k < 3; k++) {
                /* A small spark still shows and a great blaze stays within bounds, in the same colour. */
                float want = hold * 3.4f * e[k] / (top + 0.32f), *l = &rg_light[y][x][k];
                *l += (want - *l) * (want > *l ? up : down);
                left = fmaxf(left, *l);
            }
        }
    }
    alive = left > 0.004f;
    if (!alive) memset(rg_light, 0, sizeof rg_light);
    return alive;
}

/* Adds the grid's light to the pools and a little to the air. An effect's own pixels are bright as they are, and what
 * is bright already takes less, so nothing burns out. */
static void react_pool(const LmFrame *f, int w, int h, const uint32_t *atlas) {
    for (int y = 0; y < POOL_H; y++) {
        float gy = fmaxf(0, ((float)y * 2 + 1) / RG - 0.5f);
        int y0 = (int)gy < RG_H - 1 ? (int)gy : RG_H - 2;
        float fy = fminf(1, gy - (float)y0), row[RG_W][3];
        for (int x = 0; x < RG_W; x++) for (int k = 0; k < 3; k++)
            row[x][k] = rg_light[y0][x][k] + (rg_light[y0 + 1][x][k] - rg_light[y0][x][k]) * fy;
        const uint32_t *m0 = &atlas[y * 2 * LM_W], *m1 = m0 + LM_W;
        for (int x = 0; x < POOL_W; x++) {
            float gx = fmaxf(0, ((float)x * 2 + 1) / RG - 0.5f), v[3], all = 0;
            int x0 = (int)gx < RG_W - 1 ? (int)gx : RG_W - 2;
            float fx = fminf(1, gx - (float)x0);
            int own = !(m0[x * 2] >> 24) + !(m0[x * 2 + 1] >> 24) + !(m1[x * 2] >> 24) + !(m1[x * 2 + 1] >> 24);
            float keep = 1 - 0.21f * (float)own;
            for (int k = 0; k < 3; k++) all += v[k] = (row[x0][k] + (row[x0 + 1][k] - row[x0][k]) * fx) * keep;
            if (all < 0.002f || x * 2 >= w || y * 2 >= h) continue;
            float room = 1 - peak8(f->px[y * 2 * f->w + x * 2]);
            for (int k = 0; k < 3; k++) pool[y][x][k] += v[k] * room, haze[y][x][k] += v[k] * v[k] * 0.012f;
        }
    }
}

/* ---- ripples ---- */

#define HEAT_RISE 16 /* how far up the air trembles over lava, in pixels */
enum { CALM, LIQUID, GATE, HEAT };
static uint8_t surf[LM_H][LM_W], surf_kind[LM_H][LM_W]; /* what ripples in this frame, and of which kind */
static int rippling;

int lm_ripples(float *x, float *y) {
    *x = (float)atomic_load(&scroll_x), *y = (float)atomic_load(&scroll_y);
    return rippling;
}

static uint8_t steps127(float px) { return (uint8_t)(fminf(1, px / LM_RIPPLE_MAX) * 127 + 0.5f); }

/* Writes the mask's alpha from surf[]. A pixel moves by at most half its distance to the nearest one of another sort,
 * the first pixel in not at all (the upscaler blends colours across there). So what ripples never takes a colour from
 * a sprite, the shore, the interface, the black around the room or past the picture's edge, and those stay as they are. */
static void ripple_mask(const LmFrame *f, const LmTable *t, int w, int h, uint32_t *atlas) {
    static uint8_t amp[LM_H][LM_W], in[3][LM_H][LM_W];
    uint8_t sway[256] = {0}, tremble[256] = {0}, rise[LM_W] = {0}, over[LM_W] = {0};
    for (int i = 1; i <= t->ncls; i++) sway[i] = steps127(t->cls[i].ripple), tremble[i] = steps127(t->cls[i].shimmer);
    for (int y = h - 1; y >= 0; y--) {
        for (int x = 0; x < w; x++) {
            int kind = surf_kind[y][x];
            if (surf[y][x] == LIQUID) {
                amp[y][x] = sway[kind], over[x] = tremble[kind], rise[x] = over[x] ? HEAT_RISE : 0;
            } else if (surf[y][x] == GATE) {
                amp[y][x] = tremble[kind], rise[x] = 0;
            } else if (rise[x]) { /* the hot air: only before the room's own layers, and never over black */
                uint32_t m = atlas[y * LM_W + x], c = f->px[y * f->w + x];
                rise[x]--;
                if (!(m >> 8 & 255) || m >> 16 & 255 || atlas[(LM_H + y) * LM_W + x] & 0xFFFFFFu) continue;
                if ((c & 255) < 24 && (c >> 8 & 255) < 24 && (c >> 16 & 255) < 24) continue;
                surf[y][x] = HEAT, amp[y][x] = (uint8_t)(over[x] * rise[x] / HEAT_RISE);
            }
        }
    }
    /* How many pixels in, diagonals counting one, so never more than the true distance: a pixel is one further in than
     * the shallowest around it. Three steps reach LM_RIPPLE_MAX. */
    memset(in, 0, sizeof in);
    for (int y = 1; y < h - 1; y++) {
        const uint8_t *restrict u = surf[y - 1], *restrict s = surf[y], *restrict d = surf[y + 1];
        uint8_t *restrict o = in[0][y];
        for (int x = 1; x < w - 1; x++)
            o[x] = (s[x] != CALM) & (s[x - 1] == s[x]) & (s[x + 1] == s[x]) & (u[x - 1] == s[x]) & (u[x] == s[x]) &
                   (u[x + 1] == s[x]) & (d[x - 1] == s[x]) & (d[x] == s[x]) & (d[x + 1] == s[x]);
    }
    for (int k = 1; k < 3; k++) {
        for (int y = 1; y < h - 1; y++) {
            const uint8_t *restrict u = in[k - 1][y - 1], *restrict s = in[k - 1][y], *restrict d = in[k - 1][y + 1];
            uint8_t *restrict o = in[k][y];
            for (int x = 1; x < w - 1; x++)
                o[x] = u[x - 1] & u[x] & u[x + 1] & s[x - 1] & s[x] & s[x + 1] & d[x - 1] & d[x] & d[x + 1];
        }
    }
    const int half = (int)(0.5f / LM_RIPPLE_MAX * 127); /* half a pixel */
    for (int y = 0; y < LM_H; y++) {
        uint32_t *restrict p = &atlas[y * LM_W];
        for (int x = 0; x < LM_W; x++) { /* past the picture surf and in are 0 */
            int v = (in[0][y][x] + in[1][y][x] + in[2][y][x]) * half;
            v = v < amp[y][x] ? v : amp[y][x];
            v = surf[y][x] == LIQUID ? v : -v;
            p[x] = (p[x] & 0xFFFFFFu) | (uint32_t)(LM_STILL + v) << 24;
        }
    }
}

int lm_build_atlas(const LmFrame *f, uint32_t *atlas, float *ambient) {
    static Cell cells[CELLS_W * CELLS_H];
    static uint64_t last_ns;
    static int last_loc = -1;
    static float amb = 1;
    const LmTable *t = atomic_load(&table);
    int loc = atomic_load(&location), w = f->w < LM_W ? f->w : LM_W, h = f->h < LM_H ? f->h : LM_H, any = 0, effect = 0;
    float dt = last_ns && f->now_ns > last_ns ? (float)(f->now_ns - last_ns) * 1e-9f : 1.0f / 60;
    double sec = (double)f->now_ns * 1e-9;
    if (dt > 0.1f) dt = 0.1f;
    last_ns = f->now_ns;
    if (loc != last_loc) nlit = 0, last_loc = loc, memset(rg_light, 0, sizeof rg_light);
    memset(rg_in, 0, sizeof rg_in);
    memset(atlas, 0, (size_t)LM_W * LM_ATLAS_H * 4);
    memset(cells, 0, sizeof cells);
    if (rippling) memset(surf, 0, sizeof surf);
    rippling = 0;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            uint32_t m = f->mask[y * w + x], c = f->px[y * w + x];
            int px = x - f->party_dx, py = y - f->party_dy; /* the party is drawn unslid: its mask goes where it is */
            if (f->party_mask && px >= 0 && py >= 0 && px < w && py < h && f->party_mask[py * w + px])
                m = f->party_mask[py * w + px], c = f->party_px ? f->party_px[py * w + px] : c;
            atlas[y * LM_W + x] = m | 0xFF000000u;
            if ((m & 255) == LM_EFFECT || (m & 255) == LM_EFFECT_PLAIN) {
                /* alpha, which no shader reads here, 0: an effect's own pixel, for react_pool */
                atlas[y * LM_W + x] = (m & 0xFFFF00u) | ((m & 255) == LM_EFFECT ? LM_EFFECT : 64);
                float *e = rg_in[y / RG][x / RG];
                e[0] += lin8(c), e[1] += lin8(c >> 8), e[2] += lin8(c >> 16), effect++;
            }
            int l = m >> 24 ? 255 - (int)(m >> 24) : 0;
            if (!l || !t || l > t->ncls) continue;
            const LmClass *k = &t->cls[l];
            if (k->ripple > 0 || k->shimmer > 0) {
                if (!(m >> 16 & 255)) surf[y][x] = k->ripple > 0 ? LIQUID : GATE, surf_kind[y][x] = (uint8_t)l, rippling = 1;
                if (!glows(k)) continue;
            }
            any = 1;
            atlas[(LM_H + y) * LM_W + x] = (uint32_t)l; /* its kind for now: its brightness is its light's, below */
            Cell *e = &cells[y / CELL * CELLS_W + x / CELL];
            if (!e->n) *e = (Cell){.light = l, .x0 = x, .x1 = x, .y0 = y, .y1 = y};
            if (e->light != l) continue;
            e->n++, e->sx += x, e->sy += y;
            if (x < e->x0) e->x0 = x;
            if (x > e->x1) e->x1 = x;
            if (y > e->y1) e->y1 = y;
            e->col[0] += lin8(c), e->col[1] += lin8(c >> 8), e->col[2] += lin8(c >> 16);
        }
    }
    static uint8_t used[CELLS_W * CELLS_H];
    for (int i = 0; i < CELLS_W * CELLS_H; i++) used[i] = cells[i].n > 0;
    track(cells, dt);

    float dim = 0, set = -1, flick[LIGHTS_MAX];
    uint32_t glow[LIGHTS_MAX], still[256] = {0};
    for (int i = 0; t && i < nlit; i++) {
        flick[i] = flicker(&t->cls[lit[i].light], lit[i].seed, sec);
        glow[i] = glow_texel(&t->cls[lit[i].light], flick[i]);
    }
    /* Each texel blooms in time with the light it is part of; those of no light tracked (past the 64th) together. */
    for (int i = 0; any && i < CELLS_W * CELLS_H; i++) {
        if (!used[i]) continue;
        int at = cell_light[i], x0 = i % CELLS_W * CELL, y0 = i / CELLS_W * CELL;
        for (int y = y0; y < y0 + CELL && y < h; y++) {
            for (int x = x0; x < x0 + CELL && x < w; x++) {
                uint32_t *p = &atlas[(LM_H + y) * LM_W + x], l = *p;
                if (!l) continue;
                if (at >= 0 && (int)l == lit[at].light) { *p = glow[at]; continue; }
                if (!still[l]) still[l] = glow_texel(&t->cls[l], flicker(&t->cls[l], 0, sec));
                *p = still[l];
            }
        }
    }
    memset(pool, 0, sizeof pool);
    memset(haze, 0, sizeof haze);
    memset(solid, 0, sizeof solid);
    for (int i = 0; t && i < nlit; i++) {
        const LmClass *c = &t->cls[lit[i].light];
        light_pool(&lit[i], c, flick[i]);
        dim = fmaxf(dim, c->dim * lit[i].level);
    }
    for (int i = 0; t && i < t->nrooms; i++) if (t->rooms[i].loc == loc) set = t->rooms[i].ambient;
    float target = set > 0 ? set : 1 - dim;
    amb += (target - amb) * (1 - expf(-dt * 5));
    *ambient = amb;
    int react = react_grid(f, effect, w, h, loc, dt);
    if (react) react_pool(f, w, h, atlas);
    if (nlit || react) {
        find_air(f, w, h);
        for (int y = 0; y < POOL_H; y++) {
            for (int x = 0; x < POOL_W; x++) {
                float all = pool[y][x][0] + pool[y][x][1] + pool[y][x][2] + 0.02f; /* so that the share fades out too */
                uint32_t p = 0xFF000000u, a = (uint32_t)(fminf(1, solid[y][x] / all) * 255 + 0.5f) << 24;
                for (int k = 0; k < 3; k++) {
                    p |= (uint32_t)(sqrtf(fminf(1, pool[y][x][k] / 4)) * 255 + 0.5f) << (8 * k);
                    a |= (uint32_t)(sqrtf(fminf(1, haze[y][x][k] * air_in[y][x])) * 255 + 0.5f) << (8 * k);
                }
                atlas[(2 * LM_H + y) * LM_W + x] = p;
                atlas[(2 * LM_H + y) * LM_W + POOL_W + x] = a;
            }
        }
    }
    /* Where a room's lights are tagged, white pixels are no longer taken for windows. */
    if (any) for (int i = 0; i < LM_W * h; i++) if ((atlas[i] & 0xFFu) == 64) atlas[i] &= ~0xFFu;
    if (rippling) ripple_mask(f, t, w, h, atlas); /* last: up to here alpha 0 names the effects' own pixels */
    return nlit;
}
