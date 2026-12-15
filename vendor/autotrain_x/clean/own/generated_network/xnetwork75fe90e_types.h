// xnetwork75fe90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75fe90e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct Object_4;
struct LuaBinding;
struct BitCursor;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 field_1D;
    u8 unknown_1E[0x2];
    float entries;
    float field_24;
    float field_28;
    float position;
    s32 field_30;
    u8 unknown_34[0xC];
    s32 field_40;
};
static_assert(sizeof(SessionMessage) == 0x44);
struct Object_2 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_2) == 0x18F0);
struct Object_4 {
    u8 field_0;
    u8 unknown_1[0x1];
    s32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
struct LuaBinding {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 maximum00d7a248;
    u8 items_1A[6];
};
static_assert(sizeof(LuaBinding) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
