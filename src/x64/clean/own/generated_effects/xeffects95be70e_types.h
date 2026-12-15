// xeffects95be70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects95be70e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct DummyTargetVehicle;
struct Object_4;
struct PointEffect;
struct Object_6;
struct ShipNoiseInfo;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct FoliageGroupManager;
struct GeneratedModel;
struct Object_15;
struct Object_16;
struct MeshObject;
struct Object_18;
struct ParticleTexture;
struct Object_20;
struct Object_22;
struct Matrix;
struct Node;
struct Object_24;
struct Geometry;
struct DrawSection;
struct Material;
struct ShadowTextureOwner;
struct Object_29;
struct LogicalTextureBase;
struct Object_31;
struct ParticleDefinition;
struct Object_33;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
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
};
static_assert(sizeof(Object_2) == 0x44);
struct DummyTargetVehicle {
    u8 unknown_0[0x660];
    Object_1 field_660;
    u8 unknown_66C[0x4];
    Ref<PointEffect> pointEffect_670;
};
static_assert(sizeof(DummyTargetVehicle) == 0x674);
struct Object_4 {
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
};
static_assert(sizeof(Object_4) == 0x44);
struct PointEffect {
    u32 table;
    Ref<Object_9> field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_6 {
    u8 unknown_0[0x8];
    Ref<PointEffect> pointEffect_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct ShipNoiseInfo {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x18C];
    Ref<ShipNoiseInfo> shipNoiseInfo_194;
};
static_assert(sizeof(ShipNoiseInfo) == 0x198);
struct Object_8 {
    u32 table;
    Ref<Object_10> field_4;
    Ref<Object_11> field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4A4];
    s32 field_4A4;
};
static_assert(sizeof(Object_9) == 0x4A8);
struct Object_10 {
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
};
static_assert(sizeof(Object_10) == 0x40);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct FoliageGroupManager {
    u8 unknown_0[0x24];
    Ref<GeneratedModel> generatedModel_24;
    u8 unknown_28[0x4];
    float field_2C;
};
static_assert(sizeof(FoliageGroupManager) == 0x30);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_15 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x20];
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Object_15) == 0x38);
struct Object_16 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_16) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_18 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_18) == 0x1C);
struct ParticleTexture {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(ParticleTexture) == 0x8);
struct Object_20 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Node {
    s32 vtable;
    u8 unknown_4[0x30];
    Ref<Object_31> firstChild;
    u8 unknown_38[0x10];
    s32 views;
    u8 unknown_4C[0x138];
    float field_184;
    float field_188;
    Ref<Object_24> field_18C;
    s32 field_190;
    Object_22 field_194;
    s32 field_19C;
    float field_1A0;
    u8 field_1A4;
    u8 field_1A5;
    u8 unknown_1A6[0x2];
    s32 field_1A8;
    s32 field_1AC;
    u8 field_1B0;
    u8 field_1B1;
    u8 unknown_1B2[0x2];
    Ref<Geometry> geometry_1B4;
    u8 unknown_1B8[0x10];
    Ref<Geometry> geometry_1C8;
    u8 unknown_1CC[0x8];
    u8 field_1D4;
    u8 unknown_1D5[0x3];
    float field_1D8;
    float field_1DC;
    float field_1E0;
    float field_1E4;
    float field_1E8;
    s32 field_1EC;
    s32 field_1F0;
    s32 field_1F4;
    s32 field_1F8;
    Ref<Material> material_1FC;
    u8 unknown_200[0x18];
    Matrix field_218;
    u8 unknown_21C[0x3C];
    Matrix field_258;
    u8 unknown_25C[0x3C];
    Matrix field_298;
};
static_assert(sizeof(Node) == 0x29C);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4C];
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    u8 unknown_60[0x4];
    u8 field_64;
    u8 field_65;
    u8 unknown_66[0xE];
    u32 field_74;
    u8 field_78;
    u8 field_79;
    u8 unknown_7A[0x2];
};
static_assert(sizeof(Object_24) == 0x7C);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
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
struct ShadowTextureOwner {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(ShadowTextureOwner) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalTextureBase) == 0x4);
struct Object_31 {
    u8 unknown_0[0x3C];
    Ref<Object_31> field_3C;
};
static_assert(sizeof(Object_31) == 0x40);
struct ParticleDefinition {
    u8 unknown_0[0x3C];
    Ref<Object_33> children[1];
    u8 unknown_40[0xC];
    s32 childCount;
    float childInterval;
};
static_assert(sizeof(ParticleDefinition) == 0x54);
struct Object_33 {
    u8 unknown_0[0x18];
    float field_18;
};
static_assert(sizeof(Object_33) == 0x1C);
#pragma pack(pop)
}
