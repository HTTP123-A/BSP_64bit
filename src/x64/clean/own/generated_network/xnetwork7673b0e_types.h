// xnetwork7673b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7673b0e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct BitCursor;
struct Object_5;
struct SessionMessage69;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u32 name;
    u8 unknown_1C[0x8];
    s32 field_24;
    s32 field_28;
    s32 position;
    u8 unknown_30[0x1C];
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x68];
    s32 field_C0;
    u8 unknown_C4[0x50];
    s32 field_114;
    s32 field_118;
    s32 field_11C;
};
static_assert(sizeof(SessionMessage) == 0x120);
struct Object_2 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_2) == 0x18F0);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct SessionMessage69 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    Object_5 field_28;
};
static_assert(sizeof(SessionMessage69) == 0x38);
#pragma pack(pop)
}
