// xeffectsb542d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb542d0e {
#pragma pack(push, 1)
struct Object_2;
struct ParticleBlendPass;
struct PostEffect20h;
struct RenderChild;
struct Material;
struct RenderTextureSurfaceOwner;
struct SystemFogOwner;
struct Object_9;
struct FogOwner;

struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct ParticleBlendPass {
    u8 unknown_0[0x8];
    Ref<RenderChild> renderChild_8;
    Ref<RenderTextureSurfaceOwner> renderTextureSurfaceOwner_C;
    Object_2 field_10;
};
static_assert(sizeof(ParticleBlendPass) == 0x20);
struct PostEffect20h {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(PostEffect20h) == 0x8);
struct RenderChild {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderChild) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x4);
struct SystemFogOwner {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x50];
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
};
static_assert(sizeof(SystemFogOwner) == 0x78);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct FogOwner {
    u8 unknown_0[0x68];
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
};
static_assert(sizeof(FogOwner) == 0x80);
#pragma pack(pop)
}
