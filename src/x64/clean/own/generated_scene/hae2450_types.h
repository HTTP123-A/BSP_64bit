#pragma once
#include "../auto/auto_support.h"

namespace game::hae2450 {
#pragma pack(push, 1)
struct BushGroup;
struct Object_3;
struct Object_4;
struct Object_5;
struct GeneratedModel;
struct Object_7;
struct Material;
struct BushQuadNode;
struct Transform;
struct Object_11;
struct FoliageSystem;
struct TextureAtlas;
struct Object_14;

struct BushGroup {
    Ref<Object_11> field_0;
    String field_4;
    String field_C;
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    Ref<GeneratedModel> generatedModel_20;
    u8 unknown_24[0x4];
    Ref<Object_5> field_28;
    u8 unknown_2C[0xC];
    Ref<Material> material_38;
    Ref<Material> material_3C;
    u8 field_40;
    u8 unknown_41[0xF];
    s32 field_50;
};
static_assert(sizeof(BushGroup) == 0x54);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct GeneratedModel {
    s32 vtable;
    u8 unknown_4[0x134];
    u32 boundsFlags;
    u8 unknown_13C[0x48];
    Ref<BushGroup> poolChunk;
};
static_assert(sizeof(GeneratedModel) == 0x188);
struct Object_7 {
    u8 unknown_0[0xA4];
    s32 field_A4;
};
static_assert(sizeof(Object_7) == 0xA8);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct BushQuadNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BushQuadNode) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC7];
    float field_124;
};
static_assert(sizeof(Transform) == 0x128);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct FoliageSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageSystem) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
