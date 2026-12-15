// xscript97b060e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript97b060e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct StockSubscription;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_10;
struct RawStringTree;
struct Object_12;
struct HitSubscription;
struct Object_13;
struct Object_14;
struct Object_15;
struct FailureSubscription;
struct Object_18;
struct ZoneSubscription;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct StockSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 entity;
    Object_2 field_10;
    s32 vehicleClass;
    Object_3 field_20;
    s32 stock;
    Object_4 field_30;
};
static_assert(sizeof(StockSubscription) == 0x3C);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct RawStringTree {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(RawStringTree) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct HitSubscription {
    s32 vtable;
    String values;
    s32 target;
    Object_10 field_10;
    s32 targetDevice;
    Object_10 field_20;
    s32 attacker;
    Object_10 field_30;
    s32 attackType;
    RawStringTree field_40;
    s32 attackerPlayerIndex;
    Object_12 field_50;
    s32 damageCaused;
    u8 unknown_60[0x8];
    s32 fireCaused;
    u8 unknown_6C[0x8];
    s32 leakCaused;
};
static_assert(sizeof(HitSubscription) == 0x78);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_15) == 0x14);
struct FailureSubscription {
    s32 vtable;
    String values;
    s32 entity;
    Object_10 field_10;
    s32 failureType;
    RawStringTree field_20;
    s32 duration;
};
static_assert(sizeof(FailureSubscription) == 0x30);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct ZoneSubscription {
    s32 corners;
    String count;
    u8 unknown_C[0x4];
    Object_10 high;
    u8 unknown_1C[0x4];
    RawStringTree field_20;
    u8 unknown_2C[0x4];
    Object_18 field_30;
};
static_assert(sizeof(ZoneSubscription) == 0x3C);
#pragma pack(pop)
}
