// xmission425ac0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission425ac0e {
#pragma pack(push, 1)
struct Game;
struct Object_2;
struct Object_3;
struct LogicalDialogConfiguration;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct BitCursor;
struct Object_10;
struct Object_11;

struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
struct Object_2 {
    u8 unknown_0[0x18CC];
    Ref<Object_3> items_18CC[1];
};
static_assert(sizeof(Object_2) == 0x18D0);
struct Object_3 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_3) == 0x2C);
struct LogicalDialogConfiguration {
    u8 unknown_0[0x18];
    Ref<Object_6> field_18;
};
static_assert(sizeof(LogicalDialogConfiguration) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x18];
    Ref<Object_6> field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct BitCursor {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(BitCursor) == 0x10);
struct Object_10 {
    u8 items_0[1];
};
static_assert(sizeof(Object_10) == 0x1);
struct Object_11 {
    u8 unknown_0[0x3];
    Object_10 field_3;
    u8 unknown_4[0x4];
};
static_assert(sizeof(Object_11) == 0x8);
#pragma pack(pop)
}
