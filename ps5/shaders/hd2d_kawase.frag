#version 450

layout(set = 0, binding = 0) uniform sampler2D u_src;

layout(push_constant) uniform PC {
    vec4 p0; /* inv_src_w, inv_src_h, inv_dst_w, inv_dst_h */
    vec4 p1; /* bloom_thresh, bloom_knee, pass_gain, kawase_offset */
    vec4 p2;
    vec4 p3;
    vec4 p4;
    vec4 p5;
    vec4 p6;
    vec4 p7; /* light_dir_xy, mode_flags (0=down, 1=up), pad */
} pc;

layout(location = 0) in vec2 v_uv;
layout(location = 0) out vec4 o_color;

void main() {
    vec2 hp = pc.p0.xy * pc.p1.w;
    if (pc.p7.z < 0.5) {
        /* Dual Kawase 5-tap downsample */
        vec3 sum = texture(u_src, v_uv).rgb * 4.0;
        sum += texture(u_src, v_uv - hp).rgb;
        sum += texture(u_src, v_uv + hp).rgb;
        sum += texture(u_src, v_uv + vec2(hp.x, -hp.y)).rgb;
        sum += texture(u_src, v_uv + vec2(-hp.x, hp.y)).rgb;
        o_color = vec4(sum * 0.125, 1.0);
    } else {
        /* Dual Kawase 8-tap tent upsample (additive into higher mip) */
        vec3 sum = texture(u_src, v_uv + vec2(-hp.x * 2.0, 0.0)).rgb;
        sum += texture(u_src, v_uv + vec2( hp.x * 2.0, 0.0)).rgb;
        sum += texture(u_src, v_uv + vec2(0.0, -hp.y * 2.0)).rgb;
        sum += texture(u_src, v_uv + vec2(0.0,  hp.y * 2.0)).rgb;
        sum += texture(u_src, v_uv + vec2(-hp.x,  hp.y)).rgb * 2.0;
        sum += texture(u_src, v_uv + vec2( hp.x,  hp.y)).rgb * 2.0;
        sum += texture(u_src, v_uv + vec2( hp.x, -hp.y)).rgb * 2.0;
        sum += texture(u_src, v_uv + vec2(-hp.x, -hp.y)).rgb * 2.0;
        o_color = vec4((sum / 12.0) * pc.p1.z, 1.0);
    }
}
