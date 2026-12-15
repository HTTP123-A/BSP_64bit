// xrenderb52400e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb52400e {
#pragma pack(push, 1)
struct TextureVector24;
struct TextureVector12;
struct RenderServiceTextureHelper;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct PostEffect20h;
struct Object_11;
struct DepthDownscalePass;
struct ShadowTextureHolder;
struct RenderChild;
struct Material;
struct Object_15;
struct RenderTextureSurfaceOwner;
struct Downscale4x4Pass;
struct Object_18;
struct Downscale2x2Pass;
struct BrightPass;
struct Object_22;
struct Object_23;
struct BloomOwner;
struct Object_24;
struct PostEffect;
struct PooledRenderBatch;
struct ShaderStateList;
struct ShaderStatePairs;
struct ShaderSampler;
struct Object_30;

struct TextureVector24 {
    s32 field_0;
};
static_assert(sizeof(TextureVector24) == 0x4);
struct TextureVector12 {
    s32 field_0;
};
static_assert(sizeof(TextureVector12) == 0x4);
struct RenderServiceTextureHelper {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    Ref<Object_4> field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    TextureVector24 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x8];
    Ref<Object_5> field_3C;
    s32 field_40;
    u8 unknown_44[0x24];
    s32 field_68;
    u8 unknown_6C[0x4];
    Ref<Object_6> field_70;
    s32 field_74;
    u8 unknown_78[0x4];
    TextureVector24 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    TextureVector12 field_8C;
    s32 field_90;
    s32 field_94;
    Ref<Object_7> field_98;
    s32 field_9C;
    u8 unknown_A0[0x4];
    TextureVector24 field_A4;
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
};
static_assert(sizeof(RenderServiceTextureHelper) == 0xB4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct PostEffect20h {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(PostEffect20h) == 0x8);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct DepthDownscalePass {
    u8 unknown_0[0x8];
    Ref<RenderChild> renderChild_8;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_C;
    Object_11 field_10;
};
static_assert(sizeof(DepthDownscalePass) == 0x20);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
struct RenderChild {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(RenderChild) == 0x8);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x8);
struct Downscale4x4Pass {
    u8 unknown_0[0x8];
    Ref<RenderChild> renderChild_8;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_C;
    u8 unknown_10[0x200];
    Object_11 field_210;
};
static_assert(sizeof(Downscale4x4Pass) == 0x220);
struct Object_18 {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_18) == 0x2C);
struct Downscale2x2Pass {
    u8 unknown_0[0x8];
    Ref<RenderChild> renderChild_8;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_C;
    Object_11 field_10;
};
static_assert(sizeof(Downscale2x2Pass) == 0x20);
struct BrightPass {
    u8 unknown_0[0x8];
    Ref<RenderChild> renderChild_8;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_C;
    u8 unknown_10[0x200];
    u32 field_210;
    u32 field_214;
    u32 field_218;
    u32 field_21C;
    u32 field_220;
};
static_assert(sizeof(BrightPass) == 0x224);
struct Object_22 {
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_0;
    Ref<RenderTextureSurfaceOwner> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct BloomOwner {
    s32 field_0;
    s32 field_4;
    Ref<RenderChild> renderChild_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    Object_22 field_18;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_20;
    Ref<PostEffect> postEffect_24;
    Object_23 field_28;
    u8 unknown_3C[0xEC];
    u32 field_128;
    u8 unknown_12C[0xFC];
    u32 field_228;
    u8 unknown_22C[0xFC];
    u32 field_328;
    u8 unknown_32C[0x10C];
    s32 field_438;
};
static_assert(sizeof(BloomOwner) == 0x43C);
struct Object_24 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct PostEffect {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PostEffect) == 0x8);
struct PooledRenderBatch {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PooledRenderBatch) == 0x4);
struct ShaderStateList {
    Ref<ShaderStatePairs> shaderStatePairs_0;
};
static_assert(sizeof(ShaderStateList) == 0x4);
struct ShaderStatePairs {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShaderStatePairs) == 0xC);
struct ShaderSampler {
    s32 field_0;
    String field_4;
    u8 unknown_C[0xC];
    String field_18;
    u8 unknown_20[0x4];
    ShaderStateList field_24;
    ShaderStateList field_28;
};
static_assert(sizeof(ShaderSampler) == 0x2C);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
#pragma pack(pop)
}
