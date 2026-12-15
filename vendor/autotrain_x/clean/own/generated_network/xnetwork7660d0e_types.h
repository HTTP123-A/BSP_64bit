// xnetwork7660d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7660d0e {
#pragma pack(push, 1)
struct SessionMessage24;
struct BitCursor;
struct SessionMessage09;
struct Object_5;
struct SessionMessage;

struct SessionMessage24 {
    s32 slots;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    String fallback00e17669;
    s32 field_20;
};
static_assert(sizeof(SessionMessage24) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage09 {
    s32 slots;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 strings;
    String empty00f1af25;
    u32 field_20;
    u8 unknown_24[0x4];
    u32 field_28;
    s32 field_2C;
};
static_assert(sizeof(SessionMessage09) == 0x30);
struct Object_5 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_5) == 0x18F0);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    String name;
    s32 entries;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage) == 0x2C);
#pragma pack(pop)
}
