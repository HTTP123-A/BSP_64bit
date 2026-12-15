// xeffects729420e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects729420e {
#pragma pack(push, 1)
struct RefPairHolder;
struct Object_2;
struct Object_3;
struct Object_4;
struct DecalDefinition;
struct DecalListCFF230;
struct Object_8;
struct Object_9;
struct RefChain;
struct Object_11;
struct Object_12;
struct Object_13;
struct DecalRecordVector;
struct DecalSystem;
struct LuaStateOwner;
struct LuaObject;
struct DecalManager;
struct DecalListCFF2A0;
struct Matrix;
struct EffectReference;
struct RetainedReference;
struct LandFort;
struct Transform;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct PointEffect;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;

struct RefPairHolder {
    u8 unknown_0[0x14];
    Ref<Object_4> field_14;
    Ref<Object_2> field_18;
    Ref<Object_3> field_1C;
};
static_assert(sizeof(RefPairHolder) == 0x20);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct DecalDefinition {
    u8 unknown_0[0x1];
    char field_1;
    u8 unknown_2[0x2];
    Ref<char> sizedStoragePool_4;
    Ref<LuaObject> maxCount;
    float size;
    float radius;
    s32 field_14;
    s32 textureName;
    s32 shaderName;
    float lifeTime;
    float fadeOutTime;
};
static_assert(sizeof(DecalDefinition) == 0x28);
struct DecalListCFF230 {
    s32 vtable;
    u8 unknown_4[0x4];
    Ref<Object_8> field_8;
    u32 field_C;
};
static_assert(sizeof(DecalListCFF230) == 0x10);
struct Object_8 {
    u8 items_0[1];
};
static_assert(sizeof(Object_8) == 0x1);
struct Object_9 {
    u8 unknown_0[0x10];
    Ref<Object_11> field_10;
    u8 unknown_14[0x8];
    Ref<Object_12> field_1C;
    Ref<RefChain> field_20;
};
static_assert(sizeof(Object_9) == 0x24);
struct RefChain {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(RefChain) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct DecalRecordVector {
    Ref<Ref<RefPairHolder>> field_0;
    u32 field_4;
};
static_assert(sizeof(DecalRecordVector) == 0x8);
struct DecalSystem {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    DecalRecordVector field_10;
    u32 field_18;
};
static_assert(sizeof(DecalSystem) == 0x1C);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct DecalManager {
    u8 unknown_0[0x4];
    s32 decals;
    s32 field_8;
};
static_assert(sizeof(DecalManager) == 0xC);
struct DecalListCFF2A0 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    DecalRecordVector field_10;
};
static_assert(sizeof(DecalListCFF2A0) == 0x18);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EffectReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(EffectReference) == 0x4);
struct RetainedReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct LandFort {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x82];
    Ref<Transform> transform_8C;
    u8 unknown_90[0x40];
    Matrix field_D0;
    u8 unknown_D4[0x2C];
    float field_100;
    float field_104;
    float field_108;
    u8 unknown_10C[0x4];
    Ref<Object_25> field_110;
    u8 unknown_114[0x390];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_27> field_538;
    u8 unknown_53C[0x204];
    EffectReference field_740;
    RetainedReference field_744;
    float field_748;
};
static_assert(sizeof(LandFort) == 0x74C);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct Object_25 {
    u32 table;
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_26) == 0x38);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
    u8 unknown_2C[0x118];
    Ref<Object_32> field_144;
    u8 unknown_148[0x18];
    Ref<Object_32> field_160;
};
static_assert(sizeof(Object_27) == 0x164);
struct Object_28 {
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
static_assert(sizeof(Object_28) == 0x40);
struct PointEffect {
    Ref<Object_27> field_0;
    float field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_30 {
    Ref<Object_30> items_0[2];
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    Ref<Object_32> items_0[2];
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
#pragma pack(pop)
}
