// rt_test.hlsl - shaders of the RT prototype harness (rt_test.cpp). Compiled on Windows to rt_test_dxbc.h (committed), per entry point:
//   fxc /nologo /O3 /T vs_5_0|ps_5_0 /E <VSScene|PSScene|VSFull|PSCompose> /Vn dxbc_<entry> /Fh tmp.h rt_test.hlsl, headers concatenated;
// DXVK-native has no HLSL compiler. Scene pass = plain lambert (stand-in for r4's scene), compose pass = stand-in for r4's post pass.
cbuffer CB : register(b0) { float4x4 vp; float4x4 world; float4 color; float4 sun; int4 mode; };

struct VI { float3 p : POSITION; float3 n : NORMAL; };
struct VO { float4 p : SV_Position; float3 n : NORMAL; };
VO VSScene(VI i) { VO o; float4 w = mul(world, float4(i.p, 1)); o.p = mul(vp, w); o.n = mul((float3x3)world, i.n); return o; }
float4 PSScene(VO i) : SV_Target { float l = saturate(dot(normalize(i.n), sun.xyz)); return float4(color.rgb * (0.35 + 0.65 * l), 1); }

Texture2D<float4> tColor : register(t0);
Texture2D<float>  tMask  : register(t1);
Texture2D<float4> tRefl  : register(t2);
float4 VSFull(uint id : SV_VertexID) : SV_Position { float2 uv = float2((id << 1) & 2, id & 2); return float4(uv * float2(2, -2) + float2(-1, 1), 0, 1); }
float4 PSCompose(float4 pos : SV_Position) : SV_Target {
    int2 px = int2(pos.xy); float4 c = tColor.Load(int3(px, 0));
    if (mode.x == 1) c.rgb *= lerp(0.4, 1.0, tMask.Load(int3(px, 0)));      // shadows: darken the sun-lit share
    if (mode.x == 2) { float4 r = tRefl.Load(int3(px, 0)); c.rgb = lerp(c.rgb, r.rgb, r.a); }
    return c;
}
