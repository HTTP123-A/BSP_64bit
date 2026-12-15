// xscript97cc40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript97cc40e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct GenerateSubscription;
struct Object_4;
struct Object_5;
struct Object_8;
struct RawStringTree;
struct PlayerSubscription;
struct Object_10;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct GenerateSubscription {
    s32 vtable;
    s32 values;
    s32 field_8;
    s32 entityName;
    Object_2 field_10;
    s32 entityType;
    Object_3 field_20;
};
static_assert(sizeof(GenerateSubscription) == 0x2C);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct RawStringTree {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(RawStringTree) == 0xC);
struct PlayerSubscription {
    s32 vtable;
    String values;
    s32 playerIndex;
    Object_8 field_10;
    s32 event;
    RawStringTree field_20;
};
static_assert(sizeof(PlayerSubscription) == 0x2C);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_10) == 0x14);
#pragma pack(pop)
}
