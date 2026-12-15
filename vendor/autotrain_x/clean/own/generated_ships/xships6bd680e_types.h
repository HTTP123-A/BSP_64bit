// xships6bd680e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6bd680e {
#pragma pack(push, 1)
struct Object_2;
struct LandingSlotMessage;
struct BitCursor;

struct Object_2 {
    s32 field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct LandingSlotMessage {
    u8 unknown_0[0x1C];
    Object_2 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(LandingSlotMessage) == 0x38);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
