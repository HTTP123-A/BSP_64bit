// xeffectsbc7450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbc7450e {
#pragma pack(push, 1)
struct LightningModel;
struct Object_2;
struct Object_5;
struct Object_4;
struct Object_6;
struct Object_7;
struct MeshObject;
struct Geometry;
struct DrawSection;
struct Object_11;
struct Object_12;
struct Object_13;
struct Material;
struct Object_15;
struct Object_16;
struct CloudPuff;
struct GeneratedModel;
struct CloudPlaneModel;
struct LightningSegmentVector;
struct Object_21;
struct Object_22;
struct TextureAtlas;
struct Object_24;

struct LightningModel {
    s32 dir00;
    u8 unknown_4[0x180];
    Ref<Object_2> field_184;
    u8 unknown_188[0x30];
    float field_1B8;
};
static_assert(sizeof(LightningModel) == 0x1BC);
struct Object_2 {
    u8 unknown_0[0x1C];
    u32 field_1C;
    u8 unknown_20[0x4];
    Ref<Object_4> field_24;
    u32 field_28;
};
static_assert(sizeof(Object_2) == 0x2C);
struct Object_5 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_4 {
    u8 items_0[1];
    u8 unknown_1[0xF];
    Ref<Object_16> field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_6 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u16 field_6;
    u16 field_8;
    u16 field_A;
    u32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x8];
    Ref<Object_15> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct CloudPuff {
    u8 unknown_0[0xC];
    float size;
    float field_10;
    float field_14;
    u8 unknown_18[0x4];
    float field_1C;
    float items_20[1];
    u8 unknown_24[0x4];
    float items_28[1];
    u8 unknown_2C[0x4];
    u8 field_30;
    u8 unknown_31[0x3];
};
static_assert(sizeof(CloudPuff) == 0x34);
struct GeneratedModel {
    s32 vtable;
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct CloudPlaneModel {
    s32 field_0;
};
static_assert(sizeof(CloudPlaneModel) == 0x4);
struct LightningSegmentVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LightningSegmentVector) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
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
};
static_assert(sizeof(Object_22) == 0x30);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
#pragma pack(pop)
}
