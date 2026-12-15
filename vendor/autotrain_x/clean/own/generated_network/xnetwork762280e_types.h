// xnetwork762280e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork762280e {
#pragma pack(push, 1)
struct Object_2;
struct UnitMessage;
struct BitCursor;
struct SessionMessage;
struct Object_5;

struct Object_2 {
    u32 items_0[1];
};
static_assert(sizeof(Object_2) == 0x4);
struct UnitMessage {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    Object_2 unitId;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(UnitMessage) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    Object_2 name;
    Object_2 direction;
    s32 entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_5 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_5) == 0x18F0);
#pragma pack(pop)
}
