/* The mask texture's parts (ps5_lightmap.h LM_*), found from a layer mask UV (pc.p3's, 0-1 over LM_W x LM_H). */
const vec2 LM = vec2(504.0, 248.0);
const vec2 ATLAS = vec2(504.0, 620.0);

vec2 mask_uv(vec2 uv) { return clamp(uv * LM, vec2(0.5), LM - 0.5) / ATLAS; }
vec2 light_uv(vec2 uv) { return (clamp(uv * LM, vec2(0.5), LM - 0.5) + vec2(0.0, 248.0)) / ATLAS; }
vec2 pool_uv(vec2 uv) { return (clamp(uv * LM * 0.5, vec2(0.5), LM * 0.5 - 0.5) + vec2(0.0, 496.0)) / ATLAS; }
vec2 haze_uv(vec2 uv) { return (clamp(uv * LM * 0.5, vec2(0.5), LM * 0.5 - 0.5) + vec2(252.0, 496.0)) / ATLAS; }
