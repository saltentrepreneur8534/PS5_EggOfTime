#version 450
#extension GL_GOOGLE_include_directive : require
#include "hd2d_atlas.glsl"

layout(set = 0, binding = 0) uniform sampler2D u_world;
layout(set = 0, binding = 1) uniform sampler2D u_mask;
layout(set = 0, binding = 2) uniform sampler2D u_bloom;

layout(push_constant) uniform PC {
    vec4 p0; /* inv_src_w, inv_src_h, camera_x, camera_y (native pixels, for the ripples) */
    vec4 p1; /* ripple time, ripple strength (0: none), bloom_intensity, kawase_offset */
    vec4 p2; /* sobel_strength, sobel_step_x, sobel_step_y, tilt_strength */
    vec4 p3; /* mask_u0, mask_v0, mask_du, mask_dv */
    vec4 p4; /* era_shadow_rgb, era_strength */
    vec4 p5; /* era_mid_rgb, ambient (1: the scene as it is) */
    vec4 p6; /* era_high_rgb, light strength */
    vec4 p7; /* light_dir_xy, mode_flags, show lights */
} pc;

layout(location = 0) in vec2 v_uv;
layout(location = 0) out vec4 o_color;

/* The light map's light falling at a mask UV (linear, 0-4). */
vec3 pool_at(vec2 m_uv) {
    vec3 e = texture(u_mask, pool_uv(m_uv)).rgb;
    return e * e * 4.0;
}

/* The light map's light in the air itself: halos and window rays (linear, 0-1); a: how much of the light here keeps
 * off black, as a flame's does. */
vec4 haze_at(vec2 m_uv) {
    vec4 e = texture(u_mask, haze_uv(m_uv));
    return vec4(e.rgb * e.rgb, e.a);
}

float grey(vec3 c) { return dot(c, vec3(0.2126, 0.7152, 0.0722)); }

float srgb_luma(vec2 uv) {
    vec3 c = texture(u_world, clamp(uv, vec2(0.0), vec2(1.0))).rgb;
    return dot(c, vec3(0.299, 0.587, 0.114));
}

/* The mask's alpha: how far the picture ripples here, in native pixels (ps5_lightmap.h, LM_STILL and LM_RIPPLE_MAX).
 * Above 0 a liquid's slow sway, below it the quicker, rising tremble of hot air and gates. xy: the shift, never longer
 * than that; z: the crest, for a faint gleam. Every rate is a multiple of 0.1, as the time wraps at 20 pi. */
vec3 ripple_at(float a, vec2 p) {
    float t = pc.p1.x, amt = (a * 255.0 - 128.0) / 127.0;
    if (abs(amt) < 0.004) return vec3(0.0);
    p += pc.p0.zw;
    vec2 w;
    if (amt > 0.0) {
        w.x = 0.62 * sin(p.y * 0.40 - t * 2.6 + 1.2 * sin(p.x * 0.11 + t * 0.6)) + 0.38 * sin(p.y * 0.23 + p.x * 0.27 - t * 1.7);
        w.y = 0.65 * sin(p.x * 0.31 - t * 1.3 + 1.1 * sin(p.y * 0.17 + t * 0.8));
        return vec3(w * 0.83 * amt * 1.5, w.x * amt) * pc.p1.y;
    }
    w.x = sin(p.y * 0.72 + t * 5.3 + 0.9 * sin(p.x * 0.23 + t * 1.1));
    w.y = 0.45 * sin(p.y * 0.47 + p.x * 0.29 + t * 3.7);
    return vec3(w * 0.91 * -amt * 1.5, 0.0) * pc.p1.y;
}

void main() {
    vec2 m_uv = pc.p3.xy + clamp(v_uv, vec2(0.0), vec2(1.0)) * pc.p3.zw;
    vec4 m = texture(u_mask, mask_uv(m_uv));
    vec2 uv = v_uv; /* where the picture is taken from: the mask, the light and the interface stay put */
    float crest = 0.0;
    if (pc.p1.y > 0.0 && pc.p7.w < 0.5) {
        vec3 r = ripple_at(m.a, m_uv * LM);
        uv += r.xy / (LM * pc.p3.zw);
        crest = r.z;
    }
    vec3 base_srgb = texture(u_world, uv).rgb;

    /* Protect in-frame dialogue boxes and UI sprites (even at Zoom = 100%) */
    float ui_prot = smoothstep(0.15, 0.55, m.b);
    if (ui_prot >= 0.999) {
        o_color = vec4(base_srgb, 1.0);
        return;
    }
    float world_w = 1.0 - ui_prot;

    /* Light tools: the scene dimmed, the light map's texels in their light's tint, what the DS layers light in blue */
    if (pc.p7.w > 0.5) {
        vec3 tag = texture(u_mask, light_uv(m_uv)).rgb;
        float peak = max(tag.r, max(tag.g, tag.b));
        vec3 c = base_srgb * 0.35 + vec3(0.25) * sqrt(pool_at(m_uv));
        if (m.r > 0.75) c = mix(c, vec3(0.1, 0.35, 1.0), 0.45);
        if (peak > 0.02) c = mix(base_srgb, tag / peak, 0.6) + 0.15;
        o_color = vec4(mix(c, base_srgb, ui_prot), 1.0);
        return;
    }

    /* 1. Subtle top/bottom tilt-shift softness on field/overworld (0% in central playable band) */
    vec3 sampled_srgb = base_srgb;
    float tilt_amt = pc.p2.w * world_w;
    if (tilt_amt > 0.001) {
        float top_band = smoothstep(0.19, 0.0, v_uv.y);
        float bot_band = smoothstep(0.81, 1.0, v_uv.y);
        float edge = max(top_band, bot_band);
        float blur = edge * edge * tilt_amt;
        if (blur > 0.002) {
            vec2 r = vec2(0.0022, 0.0038) * blur;
            vec2 offs[4] = vec2[4](
                vec2(-r.x, -r.y * 0.85),
                vec2( r.x, -r.y * 0.85),
                vec2(-r.x,  r.y * 0.85),
                vec2( r.x,  r.y * 0.85)
            );
            vec3 acc = base_srgb * 1.5;
            float wsum = 1.5;
            for (int i = 0; i < 4; i++) {
                vec2 nuv = clamp(uv + offs[i], vec2(0.0), vec2(1.0));
                vec2 nmuv = pc.p3.xy + nuv * pc.p3.zw;
                float n_ui = smoothstep(0.15, 0.55, texture(u_mask, mask_uv(nmuv)).b);
                float nw = (1.0 - n_ui);
                acc += texture(u_world, nuv).rgb * nw;
                wsum += nw;
            }
            sampled_srgb = mix(base_srgb, acc / max(wsum, 1e-4), clamp(blur * 1.35, 0.0, 0.85));
        }
    }

    vec3 col = pow(max(sampled_srgb, vec3(0.0)), vec3(2.2)) * (1.0 + 0.09 * crest);
    vec3 bloom = texture(u_bloom, v_uv).rgb * (pc.p1.z * world_w);

    /* The light map's light, on the ground, the walls and whoever stands there; the room a little darker around it */
    vec4 air = haze_at(m_uv);
    /* Torchlight shows on walls, floors and bars; the dark behind them stays dark */
    float seen = mix(1.0, smoothstep(0.055, 0.20, max(base_srgb.r, max(base_srgb.g, base_srgb.b))), air.a);
    bloom *= seen;
    vec3 pool = pool_at(m_uv) * (pc.p6.w * world_w * seen);
    float ambient = mix(1.0, pc.p5.w, world_w);
    col *= ambient + pool;

    /* 2. World BG-only procedural Sobel normal-map relief (characters, sprites, fog/snow stay untouched) */
    float relief_amt = pc.p2.x * m.g * world_w;
    if (relief_amt > 0.001) {
        vec2 st = pc.p2.yz;
        float tl = srgb_luma(uv + vec2(-st.x, -st.y));
        float tc = srgb_luma(uv + vec2(  0.0, -st.y));
        float tr = srgb_luma(uv + vec2( st.x, -st.y));
        float ml = srgb_luma(uv + vec2(-st.x,   0.0));
        float mr = srgb_luma(uv + vec2( st.x,   0.0));
        float bl = srgb_luma(uv + vec2(-st.x,  st.y));
        float bc = srgb_luma(uv + vec2(  0.0,  st.y));
        float br = srgb_luma(uv + vec2( st.x,  st.y));

        float gx = (tr + 2.0 * mr + br) - (tl + 2.0 * ml + bl);
        float gy = (bl + 2.0 * bc + br) - (tl + 2.0 * tc + tr);
        vec2 g = clamp(vec2(gx, gy), vec2(-0.75), vec2(0.75));

        vec3 N = normalize(vec3(-g.x * 2.0, -g.y * 2.0, 1.0));
        vec2 ldir = pc.p7.xy;
        float near = clamp(grey(pool) * 1.5, 0.0, 1.0);
        if (near > 0.01) { /* lit from where the light is, not from the sky */
            vec2 px = 4.0 / LM;
            vec2 toward = vec2(grey(pool_at(m_uv + vec2(px.x, 0.0))) - grey(pool_at(m_uv - vec2(px.x, 0.0))),
                               grey(pool_at(m_uv + vec2(0.0, px.y))) - grey(pool_at(m_uv - vec2(0.0, px.y))));
            float len = length(toward);
            if (len > 1e-3) ldir = mix(ldir, toward / len * 0.75, near * smoothstep(0.001, 0.04, len));
        }
        vec3 L = normalize(vec3(ldir, 0.68));
        float ndotl = dot(N, L);
        float delta = (ndotl - L.z) * relief_amt;

        /* Warm key highlight / cool micro-shadow without distorting pixel art */
        vec3 shade = vec3(1.0) + delta * vec3(1.06, 1.02, 0.94);
        col *= clamp(shade, vec3(0.78), vec3(1.24));

        /* Soft local sheen where emissive bloom illuminates textured ground/walls */
        col += bloom * (0.20 * relief_amt * max(0.0, ndotl));
    }

    /* 3. Selective emissive bloom add with soft highlight shoulder (OLED-safe) */
    col = col + bloom / (vec3(1.0) + 0.85 * col);

    /* Halos and rays add light where the scene itself is dark; bright art under them keeps its detail */
    vec3 haze = air.rgb * (pc.p6.w * world_w * seen);
    col += haze / (vec3(1.0) + 1.5 * col);

    /* 4. Subtle era-tinted split-tone grading */
    float era_amt = pc.p4.w * world_w;
    if (era_amt > 0.001) {
        float lum = clamp(dot(col, vec3(0.2126, 0.7152, 0.0722)), 0.0, 1.0);
        float w_sh = pow(1.0 - lum, 1.5);
        float w_hi = pow(lum, 1.5);
        float w_mid = max(0.0, 1.0 - w_sh - w_hi);
        vec3 grade = pc.p4.rgb * w_sh + pc.p5.rgb * w_mid + pc.p6.rgb * w_hi;
        col *= mix(vec3(1.0), grade, era_amt);
    }

    /* Lit scenes keep their hue near white instead of clipping channel by channel */
    float lit = clamp(grey(pool) * 2.0 + grey(haze) * 8.0, 0.0, 1.0);
    vec3 over = max(col - 0.8, vec3(0.0));
    col = mix(col, min(col, vec3(0.8)) + over / (1.0 + over / 0.2), lit);

    vec3 out_srgb = pow(clamp(col, vec3(0.0), vec3(1.0)), vec3(1.0 / 2.2));
    /* A dither under one step, where the light's slow falloff would band on a dark floor */
    if (lit > 0.0) out_srgb += (fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715)))) - 0.5) / 255.0;
    o_color = vec4(mix(out_srgb, base_srgb, ui_prot), 1.0);
}
