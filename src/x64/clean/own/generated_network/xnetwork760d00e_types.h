// xnetwork760d00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork760d00e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct BitCursor;
struct Object_4;

struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    Object_2 field_1A;
    u8 unknown_22[0x2];
    Object_2 field_24;
    Object_2 position;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(SessionMessage) == 0x3C);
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
#pragma pack(pop)
}
