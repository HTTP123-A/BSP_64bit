// xmission97b9f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission97b9f0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct CommandEventSubscription;
struct Object_9;
struct Object_10;
struct Object_11;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_3) == 0x20);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct CommandEventSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 entity;
    Object_5 field_10;
    s32 target;
    Object_6 field_20;
    s32 command;
    Object_7 field_30;
    s32 status;
    Object_8 field_40;
};
static_assert(sizeof(CommandEventSubscription) == 0x4C);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_9) == 0x10);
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
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_11) == 0x18);
#pragma pack(pop)
}
