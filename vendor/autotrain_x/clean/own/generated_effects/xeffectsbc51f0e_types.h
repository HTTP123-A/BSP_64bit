// xeffectsbc51f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbc51f0e {
#pragma pack(push, 1)
struct CloudRenderModel;
struct Raw;
struct MeshObject;
struct Geometry;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct DrawSection;
struct Material;
struct CloudPlaneModelPool;
struct CloudPlaneModel;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Vector3f;
struct Object_23;
struct LightningModelPool;
struct Object_24;
struct LightningModel;

struct CloudRenderModel {
    s32 alpha0ac;
    u8 unknown_4[0x180];
    Ref<Raw> raw_184;
    u8 field_188;
    u8 unknown_189[0x3];
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
    u8 field_1A4;
    u8 unknown_1A5[0x3];
    Ref<Object_8> field_1A8;
    u8 unknown_1AC[0x8];
    u8 field_1B4;
    u8 unknown_1B5[0x13];
    float field_1C8;
    u8 unknown_1CC[0xC];
    float field_1D8;
};
static_assert(sizeof(CloudRenderModel) == 0x1DC);
struct Raw {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Raw) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct CloudPlaneModelPool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudPlaneModelPool) == 0x4);
struct CloudPlaneModel {
    s32 field_0;
    u8 unknown_4[0x180];
    float field_184;
    float field_188;
};
static_assert(sizeof(CloudPlaneModel) == 0x18C);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    s32 field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    s32 field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    s32 field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
};
static_assert(sizeof(Object_17) == 0x80);
struct Object_18 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u16 field_6;
    u16 field_8;
    u16 field_A;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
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
};
static_assert(sizeof(Object_19) == 0x60);
struct Object_20 {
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
static_assert(sizeof(Object_20) == 0x30);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_23 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct LightningModelPool {
    u8 unknown_0[0xC];
    Object_23 field_C;
    Ref<Ref<Object_24>> field_28;
    u8 unknown_2C[0x8];
    u32 field_34;
    u8 unknown_38[0x184];
    u32 field_1BC;
};
static_assert(sizeof(LightningModelPool) == 0x1C0);
struct Object_24 {
    u8 unknown_0[0xE00];
    u16 items_E00[1];
    u8 unknown_E02[0xE];
    u16 field_E10;
    u8 unknown_E12[0x2];
};
static_assert(sizeof(Object_24) == 0xE14);
struct LightningModel {
    s32 dir00;
};
static_assert(sizeof(LightningModel) == 0x4);
#pragma pack(pop)
}
