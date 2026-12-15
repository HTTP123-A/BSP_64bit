// xeffectsbc3730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbc3730e {
#pragma pack(push, 1)
struct CloudPuffPtrVector;
struct CloudSphereVector;
struct CloudClass;
struct Vector4f;
struct Object_6;
struct Object_7;
struct Object_8;
struct CloudPuff;
struct StructuredReader;
struct StructuredNode;
struct Object_12;
struct Object_13;
struct Object_14;
struct Material;
struct Object_16;
struct Object_17;
struct CloudRenderModel;
struct Transform;
struct Vector3f;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_25;
struct CloudRenderModelPool;
struct Object_26;
struct Object_27;
struct Object_28;

struct CloudPuffPtrVector {
    Ref<Object_7> field_0;
};
static_assert(sizeof(CloudPuffPtrVector) == 0x4);
struct CloudSphereVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(CloudSphereVector) == 0xC);
struct CloudClass {
    s32 center;
    s32 name;
    float field_8;
    String radius;
    s32 field_14;
    s32 field_18;
    CloudPuffPtrVector field_1C;
    s32 field_20;
    s32 field_24;
    u8 particleSystem;
    u8 unknown_29[0x3];
    float texture;
    CloudSphereVector field_30;
    float field_3C;
    u8 field_40;
    u8 unknown_41[0x3];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    u8 unknown_5C[0x4];
    String field_60;
    Ref<Material> material_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
};
static_assert(sizeof(CloudClass) == 0x90);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4f) == 0x10);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 items_0[1];
};
static_assert(sizeof(Object_7) == 0x1);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct CloudPuff {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudPuff) == 0x4);
struct StructuredReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StructuredReader) == 0x4);
struct StructuredNode {
    Ref<StructuredNode> streams;
    StructuredReader strings;
    u8 unknown_8[0xC];
    s32 field_14;
};
static_assert(sizeof(StructuredNode) == 0x18);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Material {
    u8 unknown_0[0x4];
    s32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct CloudRenderModel {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 unknown_5D[0x4F];
    float field_AC;
    u8 unknown_B0[0x70];
    float field_120;
    float field_124;
    float field_128;
    u8 unknown_12C[0x58];
    Ref<CloudClass> cloudClass_184;
    u8 unknown_188[0x4];
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
};
static_assert(sizeof(CloudRenderModel) == 0x1A4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xB3];
    u32 field_110;
    u8 unknown_114[0xC];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector3f) == 0x18);
struct Object_21 {
    u8 unknown_0[0x60];
    Ref<Object_22> field_60;
};
static_assert(sizeof(Object_21) == 0x64);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u16 field_6;
    u16 field_8;
    u16 field_A;
    u32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_25 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_25) == 0x1C);
struct CloudRenderModelPool {
    u8 unknown_0[0xC];
    Object_25 field_C;
    Ref<Ref<Object_26>> field_28;
    u8 unknown_2C[0x8];
    u32 field_34;
    u8 unknown_38[0x1B4];
    u32 field_1EC;
};
static_assert(sizeof(CloudRenderModelPool) == 0x1F0);
struct Object_26 {
    u8 unknown_0[0x1F00];
    u16 items_1F00[1];
    u8 unknown_1F02[0x1E];
    u16 field_1F20;
    u8 unknown_1F22[0x2];
};
static_assert(sizeof(Object_26) == 0x1F24);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
