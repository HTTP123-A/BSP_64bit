// xrenderb50050z_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb50050z {
#pragma pack(push, 1)
struct Object_2;
struct LuminanceOwner;
struct Material;
struct Object_4;
struct Object_5;
struct FrameTargets;
struct Object_7;
struct Camera;
struct RenderTextureSurfaceOwner;
struct PostEffect;
struct RenderChild;
struct PostEffectPass;
struct ShadowTextureHolder;

struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_2) == 0x3C);
struct LuminanceOwner {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x4];
    Object_2 field_18;
    u8 unknown_54[0x1BC];
    Ref<PostEffect> postEffect_210;
    Ref<RenderChild> renderChild_214;
    Ref<PostEffectPass> postEffectPass_218;
    Ref<PostEffectPass> postEffectPass_21C;
    Ref<PostEffectPass> postEffectPass_220;
    Ref<PostEffect> postEffect_224;
    Ref<ShadowTextureHolder> shadowTextureHolder_228;
    Ref<ShadowTextureHolder> shadowTextureHolder_22C;
    Ref<ShadowTextureHolder> shadowTextureHolder_230;
    Ref<ShadowTextureHolder> shadowTextureHolder_234;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_238;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_23C;
    float field_240;
    u8 unknown_244[0x8];
    u8 field_24C;
    u8 unknown_24D[0x3];
};
static_assert(sizeof(LuminanceOwner) == 0x250);
struct Material {
    u8 unknown_0[0x10];
    Ref<Object_4> firstTexture;
    u8 unknown_14[0x20];
    u16 textureCount;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Material) == 0x38);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct FrameTargets {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrameTargets) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x4);
struct PostEffect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffect) == 0x4);
struct RenderChild {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderChild) == 0x4);
struct PostEffectPass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffectPass) == 0x4);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
#pragma pack(pop)
}
