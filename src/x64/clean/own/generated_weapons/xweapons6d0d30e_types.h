// xweapons6d0d30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6d0d30e {
#pragma pack(push, 1)
struct AirField;
struct SessionMessage;
struct BitCursor;

struct AirField {
    u8 unknown_0[0x8C8];
    s32 field_8C8;
};
static_assert(sizeof(AirField) == 0x8CC);
struct SessionMessage {
    u8 unknown_0[0x1C];
    s32 direction;
    s32 entries;
    u32 field_24;
    u8 unknown_28[0x8];
    u32 field_30;
};
static_assert(sizeof(SessionMessage) == 0x34);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
