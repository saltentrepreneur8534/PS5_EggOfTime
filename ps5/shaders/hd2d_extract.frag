#version 450
#extension GL_GOOGLE_include_directive : require
#include "hd2d_atlas.glsl"

layout(set = 0, binding = 0) uniform sampler2D u_world;
layout(set = 0, binding = 1) uniform sampler2D u_mask;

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

vec3 eval_sample(vec2 uv) {
    vec2 cuv = clamp(uv, vec2(0.0), vec2(1.0));
    vec2 m_uv = pc.p3.xy + cuv * pc.p3.zw;
    vec3 m = texture(u_mask, mask_uv(m_uv)).rgb;
    if (m.b > 0.25) return vec3(0.0);
    vec3 tag = texture(u_mask, light_uv(m_uv)).rgb;
    float tagged = max(tag.r, max(tag.g, tag.b));
    if (m.r < 0.12 && tagged <= 0.0) return vec3(0.0);

    vec3 srgb = texture(u_world, cuv).rgb;
    vec3 lin = pow(max(srgb, vec3(0.0)), vec3(2.2));

    /* Light map: these texels are a light, whatever their brightness; the brightest a little more */
    if (tagged > 0.0) return lin * (tag * 4.0) * (0.7 + 0.6 * max(lin.r, max(lin.g, lin.b)));

    float luma = dot(lin, vec3(0.2126, 0.7152, 0.0722));

    if (m.r > 0.75) {
        /* Tier 3: True DS hardware emitters (alpha-blended light/portals, spells, 3D, brighten) */
        float mx = max(lin.r, max(lin.g, lin.b));
        float mn = min(lin.r, min(lin.g, lin.b));
        float sat = (mx > 1e-4) ? (mx - mn) / mx : 0.0;
        float energy = max(luma, mx * (0.78 + 0.30 * sat));
        float eff_thresh = pc.p1.x;
        float knee = max(pc.p1.y, 0.001);
        float soft = clamp(energy - eff_thresh + knee, 0.0, 2.0 * knee);
        soft = (soft * soft) / (4.0 * knee);
        float contrib = max(energy - eff_thresh, soft) / max(energy, 1e-4);
        return lin * contrib;
    }

    /* Tier 1: Opaque World BGs (pure all-channel peak white sunlit windows only; pie/plants/appliances stay 0) */
    float min_rgb = min(lin.r, min(lin.g, lin.b));
    float gate = smoothstep(0.90, 0.97, min_rgb);
    return lin * (gate * 0.42);
}

void main() {
    vec2 d = pc.p0.xy * 0.85;
    vec3 acc = eval_sample(v_uv + vec2(-d.x, -d.y))
             + eval_sample(v_uv + vec2( d.x, -d.y))
             + eval_sample(v_uv + vec2(-d.x,  d.y))
             + eval_sample(v_uv + vec2( d.x,  d.y));
    acc = min(acc * 0.25, vec3(4.0));
    o_color = vec4(acc, 1.0);
}
