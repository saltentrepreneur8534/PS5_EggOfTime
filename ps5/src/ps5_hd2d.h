/* PS5_EggOfTime v0.5.3 - Layer-Aware HD-2D Lite Vulkan Post-Processor (RADV). */
#pragma once

#include <stdint.h>

struct SDL_Renderer;
struct SDL_Texture;

typedef struct Ps5Hd2dParams {
    float bloom_thresh;
    float bloom_knee;
    float bloom_intensity;
    float sobel_strength;
    float sobel_step_x;
    float sobel_step_y;
    float tilt_strength;
    float mask_u0;
    float mask_v0;
    float mask_du;
    float mask_dv;
    float era_shadow[3];
    float era_mid[3];
    float era_high[3];
    float era_strength;
    float light_dir_x;
    float light_dir_y;
    float ambient;        /* light map: the scene's own light left (1: all) */
    float light_strength; /* light map: how strongly its lights fall on the scene */
    float ripple;         /* light map: how strongly tagged liquids, hot air and gates ripple (0: nothing does) */
    float ripple_t;       /* ... the time, wrapped at 20 pi seconds */
    float ripple_x;       /* ... the camera's place, native pixels: the waves stay with the water */
    float ripple_y;
    int show_lights;      /* light tools: show what counts as light */
    int nearest_world; /* 1 for Off (Pixel) mode, 0 for Sharp/Smooth/xBRZ/HD */
} Ps5Hd2dParams;

/* Runs the 6-pass HD-2D Lite Vulkan chain inside SDL3's active frame command buffer.
 * Returns 1 on success, 0 on failure (caller falls back cleanly to standard SDL blit). */
int ps5_hd2d_run(struct SDL_Renderer *ren,
                 struct SDL_Texture *world_tex,
                 struct SDL_Texture *mask_tex,
                 struct SDL_Texture *out_tex,
                 const Ps5Hd2dParams *params);

void ps5_hd2d_shutdown(void);
