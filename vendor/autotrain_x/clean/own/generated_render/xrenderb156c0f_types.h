// xrenderb156c0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb156c0f {
#pragma pack(push, 1)
struct CameraHistory;
struct Matrix;
struct SceneRenderer;
struct RenderCommand;
struct Object_6;
struct Object_7;
struct Gui;
struct Matrix4f;
struct Vector3f;
struct Camera;
struct Object_12;
struct Object_13;
struct ShadowTextureHolder;
struct ShaderConstants;
struct SizedStoragePool;
struct RenderBatch;
struct Object_19;
struct Object_18;
struct RenderTextureSurfaceOwner;
struct Material;
struct CockpitHelper;
struct FrameTargets;
struct LuminanceOwner;
struct RenderChild;
struct Object_26;
struct Object_27;
struct PostEffect20;
struct PostEffectState;
struct DistortionOwner;
struct Object_31;
struct Object_32;
struct PostEffectPass;
struct Object_34;
struct BloomOwner;
struct D3D9Surface;
struct Object_37;
struct Object_38;

struct CameraHistory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraHistory) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SceneRenderer {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    Ref<CockpitHelper> cockpitHelper_C;
    u8 unknown_10[0x8];
    Ref<Object_31> field_18;
    Ref<Object_32> field_1C;
    Ref<LuminanceOwner> luminanceOwner_20;
    Ref<PostEffectPass> postEffectPass_24;
    Ref<Object_34> field_28;
    Ref<BloomOwner> bloomOwner_2C;
    Ref<DistortionOwner> distortionOwner_30;
    Ref<PostEffectState> postEffectState_34;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_38;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_3C;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_40;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_44;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_48;
    Ref<ShadowTextureHolder> shadowTextureHolder_4C;
    u8 unknown_50[0x4];
    Ref<Object_13> field_54;
    s32 field_58;
    Ref<D3D9Surface> d3D9Surface_5C;
    Ref<Object_37> field_60;
    Ref<Object_37> field_64;
    Ref<RenderChild> renderChild_68;
    Ref<RenderChild> renderChild_6C;
    Ref<RenderChild> renderChild_70;
    Ref<RenderChild> renderChild_74;
    u8 unknown_78[0x8];
    Ref<RenderChild> renderChild_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    u8 unknown_94[0x4];
    s32 field_98;
    s32 field_9C;
    u8 unknown_A0[0x14];
    u32 field_B4;
    u8 unknown_B8[0x3C];
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    float field_10C;
    float field_110;
    float field_114;
    float field_118;
    float field_11C;
    float field_120;
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    float field_138;
    float field_13C;
    float field_140;
    float field_144;
    float field_148;
    float field_14C;
    float field_150;
    float field_154;
    float field_158;
    float field_15C;
    float field_160;
    float field_164;
    float field_168;
    float field_16C;
    float field_170;
    float field_174;
    float field_178;
    float field_17C;
    float field_180;
    float field_184;
    float field_188;
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
    u32 field_19C;
    u8 unknown_1A0[0x8];
    float field_1A8;
    float field_1AC;
    u8 unknown_1B0[0x18];
    Ref<FrameTargets> frameTargets_1C8;
    Ref<FrameTargets> frameTargets_1CC;
    u8 unknown_1D0[0x4];
    Ref<FrameTargets> frameTargets_1D4;
    float field_1D8;
    float field_1DC;
    float field_1E0;
    float field_1E4;
    float field_1E8;
    float field_1EC;
    float field_1F0;
    float field_1F4;
    float field_1F8;
    float field_1FC;
    float field_200;
    float field_204;
    float field_208;
    float field_20C;
    float field_210;
    float field_214;
    u8 unknown_218[0x2];
    u8 field_21A;
    u8 field_21B;
    u8 field_21C;
    u8 unknown_21D[0x3];
    s32 field_220;
    float field_224;
    float field_228;
    u8 unknown_22C[0x1];
    u8 field_22D;
    u8 unknown_22E[0x2A];
    float field_258;
    float field_25C;
    float field_260;
    float field_264;
    float field_268;
    float field_26C;
    float field_270;
    float field_274;
    float field_278;
    float field_27C;
    u8 unknown_280[0x2C];
    u32 field_2AC;
    u8 unknown_2B0[0x64];
    CameraHistory field_314;
    u8 unknown_318[0x244];
    u32 field_55C;
    u8 unknown_560[0x48];
    Matrix field_5A8;
    u8 unknown_5AC[0x3C];
    Matrix field_5E8;
    u8 unknown_5EC[0x5C];
    float field_648;
    float field_64C;
    Ref<PostEffect20> postEffect20_650;
    Ref<PostEffect20> postEffect20_654;
    Ref<PostEffect20> postEffect20_658;
    Ref<PostEffect20> postEffect20_65C;
    u8 unknown_660[0x4];
    Ref<PostEffect20> postEffect20_664;
    Ref<Object_13> field_668;
    Ref<Object_13> field_66C;
    Ref<Object_13> field_670;
    Ref<Object_13> field_674;
    Ref<Object_13> field_678;
    Ref<Object_27> field_67C;
    u8 field_680;
    u8 unknown_681[0x3];
};
static_assert(sizeof(SceneRenderer) == 0x684);
struct RenderCommand {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(RenderCommand) == 0x14);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
};
static_assert(sizeof(Object_7) == 0x4);
struct Gui {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gui) == 0x4);
struct Matrix4f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix4f) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    Gui field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Matrix4f field_20;
};
static_assert(sizeof(Vector3f) == 0x24);
struct Camera {
    u8 unknown_0[0xA4];
    Ref<ShaderConstants> root;
    u8 unknown_A8[0xE0];
    s32 field_188;
    u8 unknown_18C[0xC];
    u32 drawKind;
    u8 unknown_19C[0x38];
    float field_1D4;
};
static_assert(sizeof(Camera) == 0x1D8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
struct ShaderConstants {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShaderConstants) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct RenderBatch {
    u32 table;
    u8 unknown_4[0x4];
    s32 jobs;
};
static_assert(sizeof(RenderBatch) == 0xC);
struct Object_19 {
    u32 table;
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Object_19 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct CockpitHelper {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CockpitHelper) == 0x4);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
struct LuminanceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuminanceOwner) == 0x4);
struct RenderChild {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderChild) == 0x4);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct PostEffect20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffect20) == 0x4);
struct PostEffectState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffectState) == 0x4);
struct DistortionOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DistortionOwner) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct PostEffectPass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffectPass) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct BloomOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BloomOwner) == 0x4);
struct D3D9Surface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Surface) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
#pragma pack(pop)
}
