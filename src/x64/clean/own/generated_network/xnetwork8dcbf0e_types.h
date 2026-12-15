// xnetwork8dcbf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8dcbf0e {
#pragma pack(push, 1)
struct SessionMessage59;
struct BitCursor;
struct SessionMessage60;
struct SessionMessage61;

struct SessionMessage59 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    String field_18;
    u32 field_20;
};
static_assert(sizeof(SessionMessage59) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage60 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    String field_18;
};
static_assert(sizeof(SessionMessage60) == 0x20);
struct SessionMessage61 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 unknown_11[0x7];
    String field_18;
    String field_20;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(SessionMessage61) == 0x2C);
#pragma pack(pop)
}
