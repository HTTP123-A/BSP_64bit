// xeffects865e50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects865e50e {
#pragma pack(push, 1)
struct LIBINST;
struct Matrix;
struct BSP;
struct EffectManager;
struct Object_5;
struct Object_6;
struct EffectNamedRecord14Array;
struct Object_8;
struct EffectNamedRecord14;
struct SizedStoragePool;
struct EffectComponentReferenceArray;
struct Object_12;
struct Object_13;
struct SingletonLifetime;
struct Object_15;
struct EffectThunderStormInstance;
struct Object_17;
struct Object_18;
struct PointEffect;
struct Object_20;
struct Object_21;
struct DamageableClass;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;

struct LIBINST {
    s32 field_0;
};
static_assert(sizeof(LIBINST) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct BSP {
    u8 unknown_0[0x90];
    Matrix field_90;
};
static_assert(sizeof(BSP) == 0x94);
struct EffectManager {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
    s32 field_C;
};
static_assert(sizeof(EffectManager) == 0x10);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Ref<Object_5>> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct EffectNamedRecord14Array {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(EffectNamedRecord14Array) == 0xC);
struct Object_8 {
    u8 unknown_0[0x8];
    u8 items_8[20];
};
static_assert(sizeof(Object_8) == 0x1C);
struct EffectNamedRecord14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectNamedRecord14) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct EffectComponentReferenceArray {
    Ref<Ref<Object_12>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(EffectComponentReferenceArray) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_13) == 0x18);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_15> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct EffectThunderStormInstance {
    u8 unknown_0[0x1C];
    s32 light;
    s32 lightning;
};
static_assert(sizeof(EffectThunderStormInstance) == 0x24);
struct Object_17 {
    u32 table;
    Ref<Object_18> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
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
static_assert(sizeof(Object_18) == 0x40);
struct PointEffect {
    float field_0;
    s32 field_4;
};
static_assert(sizeof(PointEffect) == 0x8);
struct Object_20 {
    u8 unknown_0[0x19E0];
    Ref<Object_21> field_19E0;
    u8 unknown_19E4[0x8];
    s32 field_19EC;
    u8 unknown_19F0[0xC];
    s32 field_19FC;
};
static_assert(sizeof(Object_20) == 0x1A00);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct DamageableClass {
    u8 unknown_0[0x1C];
    s32 pointsCapacitySign;
    s32 pointsBuf;
};
static_assert(sizeof(DamageableClass) == 0x24);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_26> field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_26> field_C;
    u32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    Ref<Object_29> field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_29> field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_32> field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_32> field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
#pragma pack(pop)
}
