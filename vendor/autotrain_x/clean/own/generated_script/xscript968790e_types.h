// xscript968790e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript968790e {
#pragma pack(push, 1)
struct FailureSubscription;
struct Object_2;
struct Object_3;
struct KillSubscription;
struct Object_5;
struct Subscription;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;

struct FailureSubscription {
    u8 unknown_0[0xC];
    Ref<s32> entity;
    u8 unknown_10[0xC];
    Ref<s32> failureType;
    u8 unknown_20[0xC];
    Ref<s32> duration;
};
static_assert(sizeof(FailureSubscription) == 0x30);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct KillSubscription {
    u8 unknown_0[0x4];
    u32 values;
    s32 field_8;
    Ref<s32> conditions;
    u8 unknown_10[0xC];
    Ref<s32> lastAttacker;
    u8 unknown_20[0xC];
    Ref<s32> lastAttackerPlayerIndex;
};
static_assert(sizeof(KillSubscription) == 0x30);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Subscription {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Subscription) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
#pragma pack(pop)
}
