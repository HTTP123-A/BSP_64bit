// V7 (08/12): AMD FidelityFX FSR 1.0.2 (MIT, MOD\thirdparty\fsr1) as pixel shaders for the host's present path.
// Compiled offline by build.ps1 (fxc) into v7_easu.h / v7_rcas.h. VS = the host's blit VS (SV_Position + TEXCOORD0).
// cb b1: EASU con0..con3 (FsrEasuCon), RCAS con0 (FsrRcasCon); constants computed on the CPU in bsp_r4host.cpp (v7Con*).
#define A_GPU 1
#define A_HLSL 1
#include "ffx_a.h"
cbuffer FfxCon : register(b1) { uint4 con0; uint4 con1; uint4 con2; uint4 con3; };
Texture2D<float4> T : register(t0);
SamplerState S : register(s0);
#define FSR_EASU_F 1
AF4 FsrEasuRF(AF2 p) { return T.GatherRed(S, p); }
AF4 FsrEasuGF(AF2 p) { return T.GatherGreen(S, p); }
AF4 FsrEasuBF(AF2 p) { return T.GatherBlue(S, p); }
#define FSR_RCAS_F 1
AF4 FsrRcasLoadF(ASU2 p) { return T.Load(int3(p, 0)); }
void FsrRcasInputF(inout AF1 r, inout AF1 g, inout AF1 b) {}
#include "ffx_fsr1.h"
struct V { float4 p : SV_Position; float2 uv : TEXCOORD0; };
float4 easu(V i) : SV_Target { AF3 c; FsrEasuF(c, AU2(i.p.xy), con0, con1, con2, con3); return float4(c, 1); }
float4 rcas(V i) : SV_Target { AF1 r, g, b; FsrRcasF(r, g, b, AU2(i.p.xy), con0); return float4(r, g, b, 1); }
