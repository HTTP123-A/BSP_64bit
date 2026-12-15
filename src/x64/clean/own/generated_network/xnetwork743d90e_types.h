// xnetwork743d90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork743d90e {
#pragma pack(push, 1)
struct BSP;
struct SessionMessage;
struct BitCursor;

struct BSP {
    s32 model;
};
static_assert(sizeof(BSP) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    s32 direction;
    s32 entries;
    float field_24;
    u8 field_28;
    u8 unknown_29[0xE7];
    BSP field_110;
    u8 field_114;
    u8 unknown_115[0x1];
    u16 field_116;
};
static_assert(sizeof(SessionMessage) == 0x118);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
