// xscript869d20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript869d20e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct LuaObject;
struct TracerParameterCurve;
struct EffectLight;
struct Object_6;
struct LuaReference;
struct EffectWaterdrops;
struct Object_11;
struct EffectFlare;
struct SizedStoragePool;
struct Object_13;
struct LuaMachine;
struct Object_15;

struct Object_1 {
    u8 unknown_0[0x1A08];
    Ref<Object_2> field_1A08;
};
static_assert(sizeof(Object_1) == 0x1A0C);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct LuaObject {
    u8 unknown_0[0x3C];
    Ref<Object_11> accuracy40percentRange;
    u8 unknown_40[0x50];
    u32 field_90;
    u32 unique;
    u8 unknown_98[0x14];
    u32 field_AC;
};
static_assert(sizeof(LuaObject) == 0xB0);
struct TracerParameterCurve {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TracerParameterCurve) == 0x4);
struct EffectLight {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    Ref<Object_13> field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    Ref<Object_13> field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
};
static_assert(sizeof(EffectLight) == 0x48);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct EffectWaterdrops {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    Ref<char> field_44;
    s32 field_48;
};
static_assert(sizeof(EffectWaterdrops) == 0x4C);
struct Object_11 {
    Ref<SizedStoragePool> sizedStoragePool_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct EffectFlare {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    Object_11 flares;
};
static_assert(sizeof(EffectFlare) == 0x34);
struct SizedStoragePool {
    u8 config[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Ref<Object_13> field_18;
    Ref<Object_13> field_1C;
    u8 unknown_20[0x4];
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    u8 unknown_34[0x8];
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_13) == 0x48);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
