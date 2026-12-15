// xnetwork7608e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork7608e0e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct Object_3;
struct LuaBinding;
struct BitCursor;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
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
    u8 unknown_1B[0x9];
    u32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct Object_3 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_3) == 0x18F0);
struct LuaBinding {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 maximum00d7a248;
    Object_2 field_1A;
    u8 unknown_1B[0x5];
    Object_2 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
};
static_assert(sizeof(LuaBinding) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
