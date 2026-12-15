// xweapons6e3ba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e3ba0e {
#pragma pack(push, 1)
struct GunFireMessage;
struct BitCursor;
struct SessionMessage;

struct GunFireMessage {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(GunFireMessage) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x1C];
    u8 direction;
    u8 unknown_1D[0x3];
    u16 entries;
    u8 unknown_22[0x2];
    u32 field_24;
    u8 unknown_28[0x8];
    u32 field_30;
    u8 unknown_34[0x8];
    u32 field_3C;
    u8 unknown_40[0x8];
    u32 field_48;
};
static_assert(sizeof(SessionMessage) == 0x4C);
#pragma pack(pop)
}
