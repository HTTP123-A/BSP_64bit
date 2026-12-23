// island life: foliage sway and colour (J8, docs/proposals/visual_realism_1222.md). Pasted into the patched foliage shaders by patch_island_life.py
// (the host compiles each shader as one text); the offline test (clean/tests/island_life) compiles the same text as C++ through a small shim.
// g_life (cbFix of the VS, written by the host from the island life packet): x = game seconds, y z = wind along the ground (m/s), w = colour variation 0/1.
// Calm (wind 0): the position comes back unchanged, so the sway costs nothing to the look of a calm scene.
float3 il_sway(float3 p, float3 base, float4 life) {
    float2 w = float2(life.y, life.z);
    float ws = length(w);
#ifdef IL_PLANT_SWAY_FLOOR
    ws = max(ws, 2.0);
#endif
    if (ws < 0.01) return p;
    float2 wd = w / ws;
    float h = max(p.y - base.y, 0.0);                                         // height above the foot of the tree / bush
    float ph = dot(float2(base.x, base.z), float2(0.0731, 0.1173));           // each plant its own phase
    float t = life.x;
    float k = saturate(ws / 20.0);                                            // 0 calm .. 1 at 20 m/s (gale)
    float lean = k * (0.035 + 0.02 * sin(t * 0.9 + ph) + 0.01 * sin(t * 2.3 + ph * 1.7));   // radians: steady lean + slow gusts
    float bend = lean * h * saturate(h / 20.0);                               // the trunk bends: the top moves most (20 m palm, gale: ~1.3 m)
    float2 rr = float2(p.x - base.x, p.z - base.z);
    float r = length(rr);
    float flutter = k * 0.04 * r * sin(t * 4.1 + ph * 3.0 + r * 0.9) * saturate(h / 4.0);   // fronds / leaves flap up and down, more at their ends
    return float3(p.x + wd.x * bend, p.y + flutter, p.z + wd.y * bend);
}
// colour of one plant (by its foot): brightness +-12 %, hue toward yellow / blue-green +-8 %; returns tint - 1 (0 = as painted)
float3 il_tint(float3 base, float4 life) {
    if (life.w < 0.5) return float3(0.0, 0.0, 0.0);
    float2 q = frac(float2(base.x, base.z) * float2(0.1031, 0.1030));
    q = q + dot(q, float2(q.y, q.x) + float2(33.33, 33.33));
    float h1 = frac((q.x + q.y) * q.x), h2 = frac((q.x + q.y) * q.y);
    float bright = 0.12 * (2.0 * h1 - 1.0), hue = 0.08 * (2.0 * h2 - 1.0);
    return float3(bright + hue, bright, bright - 1.2 * hue);
}
