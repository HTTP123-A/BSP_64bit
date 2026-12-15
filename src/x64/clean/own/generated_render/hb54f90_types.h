#pragma once
#include "../auto/auto_support.h"

namespace game::hb54f90 {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct BloomOwner;
struct ShadowTextureHolder;
struct Object_6;
struct RenderTextureSurfaceOwner;
struct PostEffect20h;
struct RenderChild;
struct Material;

struct Object_2 {
    Ref<ShadowTextureHolder> shadowTextureHolder_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct BloomOwner {
    u8 unknown_0[0x8];
    Ref<RenderChild> renderChild_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    Object_2 field_18;
    u8 unknown_20[0x4];
    Ref<RenderChild> renderChild_24;
    Object_3 field_28;
    u8 unknown_30[0xF8];
    Object_3 field_128;
    u8 unknown_130[0xF8];
    Object_3 field_228;
    u8 unknown_230[0xF8];
    Object_3 field_328;
    u8 unknown_330[0xF8];
    Object_3 field_428;
    Object_3 field_430;
    float field_438;
};
static_assert(sizeof(BloomOwner) == 0x43C);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct RenderTextureSurfaceOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderTextureSurfaceOwner) == 0x4);
struct PostEffect20h {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PostEffect20h) == 0x4);
struct RenderChild {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderChild) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
#pragma pack(pop)
}
