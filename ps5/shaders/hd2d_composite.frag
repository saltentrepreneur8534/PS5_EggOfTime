#version 450

layout(set = 0, binding = 0) uniform sampler2D u_world;
layout(set = 0, binding = 1) uniform sampler2D u_mask;
layout(set = 0, binding = 2) uniform sampler2D u_bloom;

layout(push_constant) uniform PC {
    vec4 p0; /* inv_src_w, inv_src_h, inv_dst_w, inv_dst_h */
    vec4 p1; /* bloom_thresh, bloom_knee, bloom_intensity, kawase_offset */
    vec4 p2; /* sobel_strength, sobel_step_x, sobel_step_y, tilt_strength */
    vec4 p3; /* mask_u0, mask_v0, mask_du, mask_dv */
    vec4 p4; /* era_shadow_rgb, era_strength */
    vec4 p5; /* era_mid_rgb, pad */
    vec4 p6; /* era_high_rgb, pad */
    vec4 p7; /* light_dir_xy, mode_flags, pad */
} pc;

layout(location = 0) in vec2 v_uv;
layout(location = 0) out vec4 o_color;

float srgb_luma(vec2 uv) {
    vec3 c = texture(u_world, clamp(uv, vec2(0.0), vec2(1.0))).rgb;
    return dot(c, vec3(0.299, 0.587, 0.114));
}

void main() {
    vec3 base_srgb = texture(u_world, v_uv).rgb;
    vec2 m_uv = pc.p3.xy + clamp(v_uv, vec2(0.0), vec2(1.0)) * pc.p3.zw;
    vec3 m = texture(u_mask, m_uv).rgb;

    /* Protect in-frame dialogue boxes and UI sprites (even at Zoom = 100%) */
    float ui_prot = smoothstep(0.15, 0.55, m.b);
    if (ui_prot >= 0.999) {
        o_color = vec4(base_srgb, 1.0);
        return;
    }
    float world_w = 1.0 - ui_prot;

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
                vec2 nuv = clamp(v_uv + offs[i], vec2(0.0), vec2(1.0));
                vec2 nmuv = pc.p3.xy + nuv * pc.p3.zw;
                float n_ui = smoothstep(0.15, 0.55, texture(u_mask, nmuv).b);
                float nw = (1.0 - n_ui);
                acc += texture(u_world, nuv).rgb * nw;
                wsum += nw;
            }
            sampled_srgb = mix(base_srgb, acc / max(wsum, 1e-4), clamp(blur * 1.35, 0.0, 0.85));
        }
    }

    vec3 col = pow(max(sampled_srgb, vec3(0.0)), vec3(2.2));
    vec3 bloom = texture(u_bloom, v_uv).rgb * (pc.p1.z * world_w);

    /* 2. World BG-only procedural Sobel normal-map relief (characters, sprites, fog/snow stay untouched) */
    float relief_amt = pc.p2.x * m.g * world_w;
    if (relief_amt > 0.001) {
        vec2 st = pc.p2.yz;
        float tl = srgb_luma(v_uv + vec2(-st.x, -st.y));
        float tc = srgb_luma(v_uv + vec2(  0.0, -st.y));
        float tr = srgb_luma(v_uv + vec2( st.x, -st.y));
        float ml = srgb_luma(v_uv + vec2(-st.x,   0.0));
        float mr = srgb_luma(v_uv + vec2( st.x,   0.0));
        float bl = srgb_luma(v_uv + vec2(-st.x,  st.y));
        float bc = srgb_luma(v_uv + vec2(  0.0,  st.y));
        float br = srgb_luma(v_uv + vec2( st.x,  st.y));

        float gx = (tr + 2.0 * mr + br) - (tl + 2.0 * ml + bl);
        float gy = (bl + 2.0 * bc + br) - (tl + 2.0 * tc + tr);
        vec2 g = clamp(vec2(gx, gy), vec2(-0.75), vec2(0.75));

        vec3 N = normalize(vec3(-g.x * 2.0, -g.y * 2.0, 1.0));
        vec3 L = normalize(vec3(pc.p7.x, pc.p7.y, 0.68));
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

    vec3 out_srgb = pow(clamp(col, vec3(0.0), vec3(1.0)), vec3(1.0 / 2.2));
    o_color = vec4(mix(out_srgb, base_srgb, ui_prot), 1.0);
}
