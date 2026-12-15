// xrenderadac90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderadac90e {
#pragma pack(push, 1)
struct TerrainRenderObject;
struct Object_3;
struct TerrainRenderBlock;
struct MeshObject;
struct RenderFrameCounters;
struct RenderService;
struct ShadowTextureOwner;
struct Object_8;
struct ShadowTextureHolder;
struct MaterialRecords;
struct Exception_std;
struct Object_12;

struct TerrainRenderObject {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x18];
    Ref<MeshObject> meshObject_28;
    Ref<MeshObject> meshObject_2C;
    u8 unknown_30[0x8];
    u8 field_38;
    u8 unknown_39[0x7];
    u8 field_40;
    u8 unknown_41[0x1B];
    Ref<TerrainRenderObject> terrainRenderObject_5C;
};
static_assert(sizeof(TerrainRenderObject) == 0x60);
struct Object_3 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct TerrainRenderBlock {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    Object_3 field_28;
    u8 unknown_30[0x8];
    Object_3 field_38;
};
static_assert(sizeof(TerrainRenderBlock) == 0x40);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct RenderFrameCounters {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9C;
    u8 unknown_A0[0xA0];
    s32 field_140;
    s32 field_144;
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    s32 field_154;
    s32 field_158;
    s32 field_15C;
    s32 field_160;
    s32 field_164;
    s32 field_168;
    s32 field_16C;
    s32 field_170;
    s32 field_174;
    s32 field_178;
};
static_assert(sizeof(RenderFrameCounters) == 0x17C);
struct RenderService {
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
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    s32 field_64;
    u8 unknown_68[0x1B1];
    u8 field_219;
    u8 unknown_21A[0x2];
};
static_assert(sizeof(RenderService) == 0x21C);
struct ShadowTextureOwner {
    u8 unknown_0[0x3C];
    Ref<ShadowTextureHolder> shadowTextureHolder_3C;
};
static_assert(sizeof(ShadowTextureOwner) == 0x40);
struct Object_8 {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(Object_8) == 0x64);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
struct MaterialRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MaterialRecords) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
