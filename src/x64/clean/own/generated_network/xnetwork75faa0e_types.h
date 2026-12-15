// xnetwork75faa0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75faa0e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct BitCursor;
struct Object_4;
struct SessionMessage86;

struct Object_2 {
    u8 field_0;
    u8 unknown_1[0x1FB];
    u16 field_1FC;
    u8 unknown_1FE[0x2];
};
static_assert(sizeof(Object_2) == 0x200);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u8 name[510];
    u8 unknown_216[0x2];
};
static_assert(sizeof(SessionMessage) == 0x218);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_4 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_4) == 0x18F0);
struct SessionMessage86 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u8 items_18[510];
    u8 unknown_216[0x2];
};
static_assert(sizeof(SessionMessage86) == 0x218);
#pragma pack(pop)
}
