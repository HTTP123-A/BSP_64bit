// xeffectsb2ffe0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb2ffe0e {
#pragma pack(push, 1)
struct MaterialEffectRecords;
struct MaterialEffectCacheEntry;
struct Object_4;
struct Object_5;
struct MaterialEffect;
struct ShaderDescriptor;
struct MaterialSection;
struct MaterialPass;
struct Object_10;
struct Object_12;
struct Object_11;
struct Object_13;
struct ShaderConstant;
struct Object_16;
struct Object_15;
struct DrawSection;
struct Object_18;
struct ConstructNativeGenericInstanceGenerator;
struct BuildingInstanceGenerator;
struct InstanceGeneratorBinding;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct SizedStoragePool;
struct Object_29;
struct VFS;

struct MaterialEffectRecords {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MaterialEffectRecords) == 0xC);
struct MaterialEffectCacheEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MaterialEffectCacheEntry) == 0x4);
struct Object_4 {
    u8 items_0[1];
};
static_assert(sizeof(Object_4) == 0x1);
struct Object_5 {
    Ref<MaterialPass> materialPass_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct MaterialEffect {
    u8 items_0[200];
    Object_4 field_C8;
    u8 unknown_C9[0x7];
    Ref<MaterialPass> materialPass_D0;
    u8 unknown_D4[0x2C];
    Object_5 field_100;
    u8 unknown_108[0x30];
    Ref<MaterialPass> materialPass_138;
    u8 field_13C;
    u8 unknown_13D[0x3];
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
};
static_assert(sizeof(MaterialEffect) == 0x178);
struct ShaderDescriptor {
    u8 table[40];
    String field_28;
    u8 unknown_30[0x14];
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    String items_48[23];
    String field_100;
    s32 field_108;
    Ref<ShaderDescriptor> shaderDescriptor_10C;
};
static_assert(sizeof(ShaderDescriptor) == 0x110);
struct MaterialSection {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x68];
    Ref<Object_15> field_70;
    Ref<Object_11> field_74;
};
static_assert(sizeof(MaterialSection) == 0x78);
struct MaterialPass {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 target;
};
static_assert(sizeof(MaterialPass) == 0xC);
struct Object_10 {
    u8 unknown_0[0x80];
    Ref<String> items_80[1];
    u8 unknown_84[0x7C];
    s32 field_100;
};
static_assert(sizeof(Object_10) == 0x104);
struct Object_12 {
    Ref<ShaderConstant> shaderConstant_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 unknown_0[0x78];
    Object_12 field_78;
};
static_assert(sizeof(Object_11) == 0x80);
struct Object_13 {
    Ref<Object_4> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct ShaderConstant {
    u8 unknown_0[0x20];
    u32 field_20;
};
static_assert(sizeof(ShaderConstant) == 0x24);
struct Object_16 {
    Ref<ShaderConstant> shaderConstant_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_15 {
    u8 unknown_0[0x78];
    Object_16 field_78;
};
static_assert(sizeof(Object_15) == 0x80);
struct DrawSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DrawSection) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct ConstructNativeGenericInstanceGenerator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ConstructNativeGenericInstanceGenerator) == 0x4);
struct BuildingInstanceGenerator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BuildingInstanceGenerator) == 0x4);
struct InstanceGeneratorBinding {
    u32 table;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(InstanceGeneratorBinding) == 0x10);
struct Object_22 {
    u8 unknown_0[0xC];
    Ref<Object_24> field_C;
    Ref<Object_23> field_10;
    u8 unknown_14[0x4];
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_22) == 0x20);
struct Object_23 {
    u8 unknown_0[0x198];
    u32 field_198;
};
static_assert(sizeof(Object_23) == 0x19C);
struct Object_24 {
    u8 unknown_0[0x170];
    Ref<Object_25> field_170;
};
static_assert(sizeof(Object_24) == 0x174);
struct Object_25 {
    u8 unknown_0[0x1C];
    Ref<Ref<Object_26>> field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_25) == 0x24);
struct Object_26 {
    u8 unknown_0[0x8];
    Ref<s32> field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0xE];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_27) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
