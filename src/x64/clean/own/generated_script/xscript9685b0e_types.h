// xscript9685b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9685b0e {
#pragma pack(push, 1)
struct HitSubscription;
struct Object_2;
struct Object_3;
struct ExitZoneSubscription;
struct Object_5;
struct Object_6;

struct HitSubscription {
    u8 unknown_0[0xC];
    Ref<s32> target;
    u8 unknown_10[0xC];
    Ref<s32> targetDevice;
    u8 unknown_20[0xC];
    Ref<s32> attacker;
    u8 unknown_30[0xC];
    Ref<s32> attackType;
    u8 unknown_40[0xC];
    Ref<s32> attackerPlayerIndex;
    u8 unknown_50[0xC];
    Ref<s32> damageCaused;
    u8 unknown_60[0x8];
    Ref<s32> fireCaused;
    u8 unknown_6C[0x8];
    Ref<s32> leakCaused;
};
static_assert(sizeof(HitSubscription) == 0x78);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct ExitZoneSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> exited;
};
static_assert(sizeof(ExitZoneSubscription) == 0x20);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
