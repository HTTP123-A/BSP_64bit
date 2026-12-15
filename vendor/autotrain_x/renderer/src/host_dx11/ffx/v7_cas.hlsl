// V7 (08/12): AMD FidelityFX CAS 1.0.2 (MIT, MOD\thirdparty\cas), sharpen only (no resize) at native resolution.
// Compiled offline by build.ps1 (fxc) into v7_cas.h. cb b1: const0, const1 from CasSetup (computed in bsp_r4host.cpp).
#define A_GPU 1
#define A_HLSL 1
#include "ffx_a.h"
cbuffer FfxCon : register(b1) { uint4 const0; uint4 const1; uint4 pad0; uint4 pad1; };
Texture2D<float4> T : register(t0);
AF3 CasLoad(ASU2 p) { return T.Load(int3(p, 0)).rgb; }
void CasInput(inout AF1 r, inout AF1 g, inout AF1 b) {}
#include "ffx_cas.h"
struct V { float4 p : SV_Position; float2 uv : TEXCOORD0; };
float4 cas(V i) : SV_Target { AF1 r, g, b; CasFilter(r, g, b, AU2(i.p.xy), const0, const1, true); return float4(r, g, b, 1); }
