// xscene7077b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7077b0e {
#pragma pack(push, 1)
struct FishSchoolParams;
struct Geometry;
struct FishSchoolModel;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_7;
struct FishSchoolDesc;
struct MeshObject;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_18;
struct Object_17;
struct Object_16;
struct Object_15;
struct Object_14;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Material;
struct Object_29;
struct DrawSection;
struct Object_31;
struct GeneratedModel;
struct FishSchool;
struct SizedStoragePool;
struct Object_35;
struct FlagParams;
struct FlagModel;
struct Object_38;

struct FishSchoolParams {
    s32 count00;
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
    String field_54;
};
static_assert(sizeof(FishSchoolParams) == 0x5C);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Geometry) == 0xC);
struct FishSchoolModel {
    s32 field_0;
    FishSchoolParams field_4;
    Ref<Object_5> field_60;
    Ref<Object_7> field_64;
    float field_68;
    Geometry field_6C;
    Ref<GeneratedModel> generatedModel_78;
    u8 unknown_7C[0x108];
    Ref<FishSchoolModel> fishSchoolModel_184;
};
static_assert(sizeof(FishSchoolModel) == 0x188);
struct Object_5 {
    u8 items_0[1];
};
static_assert(sizeof(Object_5) == 0x1);
struct Object_6 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_8) == 0x24);
struct Object_7 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    u8 items_C[1];
    u8 unknown_D[0x17];
    float field_24;
};
static_assert(sizeof(Object_7) == 0x28);
struct FishSchoolDesc {
    s32 vtable00;
    u8 unknown_4[0x54];
    String field_58;
    s32 field_60;
    s32 field_64;
};
static_assert(sizeof(FishSchoolDesc) == 0x68);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x18];
    s32 field_28;
    u8 unknown_2C[0x8];
    s32 field_34;
    Ref<Object_20> field_38;
    Ref<Object_21> field_3C;
    Ref<Object_22> field_40;
    Ref<Object_23> field_44;
};
static_assert(sizeof(Object_12) == 0x48);
struct Object_13 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_18 {
    u16 field_0;
};
static_assert(sizeof(Object_18) == 0x2);
struct Object_17 {
    u16 field_0;
    Object_18 field_2;
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_16 {
    u16 field_0;
    u16 field_2;
    Object_17 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_15 {
    u16 field_0;
    Object_16 field_2;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_14 {
    u16 field_0;
    u8 items_2[10];
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_19 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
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
struct Object_31 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
};
static_assert(sizeof(Object_31) == 0x19F0);
struct GeneratedModel {
    u32 table;
    u8 unknown_4[0x180];
    s32 poolChunk;
};
static_assert(sizeof(GeneratedModel) == 0x188);
struct FishSchool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FishSchool) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_35 {
    u8 unknown_0[0x34];
    Ref<Object_35> field_34;
    u8 unknown_38[0x4];
    Ref<Object_35> field_3C;
    u8 unknown_40[0x8];
    s32 field_48;
};
static_assert(sizeof(Object_35) == 0x4C);
struct FlagParams {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(FlagParams) == 0x14);
struct FlagModel {
    u8 unknown_0[0x18C];
    u32 name;
    u8 unknown_190[0x4];
    Ref<FlagModel> flagModel_194;
    Ref<Geometry> geometry_198;
};
static_assert(sizeof(FlagModel) == 0x19C);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
#pragma pack(pop)
}
