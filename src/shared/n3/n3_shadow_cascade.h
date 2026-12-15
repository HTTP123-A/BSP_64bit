// n3_shadow_cascade.h - N3 GameFrame: the game's directional shadow cascades, ported from the exe (shadow_cascade_port,
// 10/12/2026, CHUA THU trong game). Replaces N3's self-built BuildCascades/PatchCascades (SAME_PATH_AUDIT item 3).
//
// Exe functions ported (bsp.exe, addresses of the Steam image):
//   00A8F3B0 BSP_ShadowMap_UpdateViewFromCamera  light direction: normalize(light +1E0h), |y| >= tan(0.436332f), normalize
//   00A8EA20 submit cascades                     limits 35/100/300/1000, n_opt factor 1.5, 4 x 00A8BD20 on [5,35] [35,100] ..
//   00A8BD20 fit one cascade (LiSPSM-style)      cascade matrix +44h, shader matrix +144h, depth column +4ACh, cascade camera
//   00A8AAA0 viewport (atlas tile) matrix        bias matrices +244h (owner +388h/+38Ch = shadow map size)
//   helpers 00413920 (4x4 multiply), 004142E0 (point), 00B62D10 (vec4), 00B63B30 (affine inverse), 00B63F10 (look-at LH),
//   00B62A10 (ortho off-centre LH), 00419440/00419510 (length/normalize), 004F9B30 (cross), 00412E20 (tan = FSINCOS),
//   00415550/00415510 (max/min by ref), 00BF7030 (_CIsqrt), 00B6FCB0 view = inverse(world), 00B70490 VP = view * proj,
//   00B71490 set view (world = inverse(view), so the cascade camera's view is inverse(inverse(view))).
// Where the constants go (00B46A70 BSP_ShaderConstants_GatherAndUploadSystemPrefix, VS and PS alike):
//   c53..c68 cShadowMapMat0..3  = owner +144h + 40h*i transposed (register r = column r), column 2 = depth column i
//   c69.xyz  cShadowLightDir    = owner +38h (w never written)
//   c70      cShadowLimits      = owner +390h = 35, 100, 300, 1000
//   c71      cShadowDepthScale  = [camera +43Ch]: for the cascade camera i = depth column i (owner +4ACh + 10h*i);
//                                 the main camera has no pointer (c71 is not written for it)
//   c15..c18 cViewProjMat       = the camera's VP: for the caster pass of cascade i = cascade camera VP (casterVP[i])
//   c7..c10  cViewMat           = casterView[i] in the caster pass; c23..c26 cProjMat = casterProj[i]
//   PS c76   cShadowMapSizeData = (W, H, 1/W, 1/H)
// Receivers: every shader that declares cShadowMapMat0..3 / cShadowLimits (textured*6, tree*6, building*6 ... AND the ocean
// oceanshadow*4 / oceanshadow_vsampler4*) gets the same c53..c70 in the same frame (trace: identical bits, only c69.w differs).
// Caster i renders into atlas tile i: viewport (0,0) (1024,0) (0,1024) (1024,1024), 1024 x 1024 each, in a 2048^2 map.
//
// Precision: the shadow update runs on the game's main thread with x87 PC24 (verified: 120 / 120 frames of the BSM04 traces
// 20261210_163148_f1762 / 163155_f1994 bit-identical with PC24, not with PC53). X = float models PC24, X = double PC53.
// Pure C++ (no D3D, no x87): needs /fp:precise (no FMA contraction) so every X operation rounds on its own.
#pragma once
#include <cstdint>

namespace n64::n3::shadow_cascade {

enum class Precision { PC24, PC53 };

struct Input {
    float world[16];        // render camera world matrix (+F0h), row-vector rows right, up, forward, position = cInvViewMat
    float fov;              // vertical fov, radians (+1C4h)
    float aspect;           // +1C8h (the game: float(16/9) = 1.77777779 at 1920x1080)
    float lightDir[3];      // directional light +1E0h = cDirLightWorldSpaceDir (c52.xyz) of the main pass
    bool lightValid = true; // light vslot 0Ch answered true; false -> direction (0, 1, 0)
    uint32_t mapW = 2048, mapH = 2048;   // shadow map (owner +388h / +38Ch)
    uint32_t tileW = 1024, tileH = 1024; // cascade viewports (owner +10h..+1Ch)
};

struct Output {
    float view[16];             // render camera view (00B6FCB0 = 00B63B30(world))
    float dir[3];               // owner +38h, cShadowLightDir
    float limits[4];            // owner +390h, cShadowLimits
    float bias[4][16];          // owner +244h + 40h*i (tile matrices)
    float cascade[4][16];       // owner +44h + 40h*i = V * T * P' * LA * X * mirror
    float shader[4][16];        // owner +144h + 40h*i = cascade * bias, column 2 = depth column
    float depth[4][4];          // owner +4ACh + 10h*i (light view depth column) = c71 of caster i
    float casterView[4][16];    // cascade camera view after 00B71490 (inverse(inverse(view)))
    float casterProj[4][16];    // cascade camera projection = T * P' * LA * X * mirror
    float casterVP[4][16];      // 00B70490 of the cascade camera = c15..c18 of caster i
    uint8_t behind[4];          // owner +3A0h + i: post-perspective light point had w < 0
    uint8_t orthoFit[4];        // |w| <= 0.001: the ortho-box branch (00A8C9F3) was taken (diagnostic, not an owner field)
    int32_t viewport[4][4];     // x, y, w, h of tile i
    float sizeData[4];          // PS c76

    // Register form (what the game uploads): reg[k][c] = m[c*4 + k] for the 4 registers of a row-vector matrix.
    void ShadowRegs(float c53[16][4]) const;              // c53..c68
    void CasterVPRegs(int i, float c15[4][4]) const;      // c15..c18 of caster i
    void LightRegs(float c69[4], float c70[4]) const;     // c69.xyz (w left as given), c70
};

// The whole per-frame cascade update (00A8F3B0 -> 00A8EA20 -> 4 x 00A8BD20). Thread safe (no globals).
void Compute(const Input& in, Output& out, Precision pc = Precision::PC24);

// Exe leaf helpers, exposed for the unit test (row-vector 4x4, m[r*4+c]). Outputs must not alias inputs.
namespace exe {
void Multiply(float out[16], const float a[16], const float b[16], Precision pc);       // 00413920 out = a * b
void InvertAffine(float out[16], const float m[16], Precision pc);                      // 00B63B30
void LookAtLH(float out[16], const float eye[3], const float at[3], const float up[3], Precision pc);   // 00B63F10
void OrthoOffCenterLH(float out[16], float l, float r, float b, float t, float zn, float zf, Precision pc); // 00B62A10
void TransformPoint(float out[3], const float p[3], const float m[16], Precision pc);    // 004142E0
void Transform4(float out[4], const float v[4], const float m[16], Precision pc);       // 00B62D10
void Normalize(float out[3], const float v[3], Precision pc);                           // 00419510
float Tan(float x, Precision pc);                                                       // 00412E20
void ViewportBias(float out[16], int x, int y, int w, int h, uint32_t mapW, uint32_t mapH, Precision pc);  // 00A8AAA0
}  // namespace exe

}  // namespace n64::n3::shadow_cascade
