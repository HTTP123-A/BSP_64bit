// xscript97a450e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript97a450e {
#pragma pack(push, 1)
struct Object_3;
struct Object_4;
struct KillSubscription;
struct Object_5;
struct Object_6;
struct Object_8;
struct Object_9;
struct ExitZoneSubscription;
struct Object_10;
struct Object_11;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct KillSubscription {
    s32 vtable;
    String values;
    s32 conditions;
    Object_3 field_10;
    s32 lastAttacker;
    Object_3 field_20;
    s32 lastAttackerPlayerIndex;
    Object_4 field_30;
};
static_assert(sizeof(KillSubscription) == 0x3C);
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
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct ExitZoneSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 entity;
    Object_8 field_10;
    s32 exited;
    Object_9 field_20;
};
static_assert(sizeof(ExitZoneSubscription) == 0x2C);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x2];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_11) == 0x10);
#pragma pack(pop)
}
