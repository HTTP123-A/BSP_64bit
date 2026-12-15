// xnetwork75dc20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75dc20e {
#pragma pack(push, 1)
struct SessionMessage27;
struct Object_2;
struct SessionMessage28;
struct SessionMessage37;
struct BitCursor;
struct SessionMessage29;
struct Session;

struct SessionMessage27 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage27) == 0x18);
struct Object_2 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_2) == 0x18F0);
struct SessionMessage28 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage28) == 0x18);
struct SessionMessage37 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(SessionMessage37) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage29 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage29) == 0x18);
struct Session {
    u8 unknown_0[0x10];
    u8 phase248;
    u8 unknown_11[0x7];
    s32 nonce268;
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Session) == 0x20);
#pragma pack(pop)
}
