// xnetwork75d660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75d660e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage04;
struct BitCursor;
struct SessionMessage06;
struct Object_5;
struct SessionMessage25;
struct Session;
struct SessionMessage26;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SessionMessage04 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    Object_2 field_18;
    s32 field_20;
    s32 field_24;
    u32 field_28;
    u8 unknown_2C[0x1C];
    u32 field_48;
    u8 unknown_4C[0x4];
    u32 field_50;
    u32 field_54;
    u8 field_58;
    u8 unknown_59[0x3];
    u32 field_5C;
    u8 field_60;
    u8 field_61;
    u8 items_62[60];
    u8 field_9E;
    u8 unknown_9F[0x1];
    Object_2 field_A0;
    u8 unknown_A8[0x8];
    u32 field_B0;
    s32 field_B4;
    u32 field_B8;
    u32 field_BC;
};
static_assert(sizeof(SessionMessage04) == 0xC0);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage06 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    Object_2 field_18;
};
static_assert(sizeof(SessionMessage06) == 0x20);
struct Object_5 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_5) == 0x18F0);
struct SessionMessage25 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(SessionMessage25) == 0x8);
struct Session {
    u8 unknown_0[0x10];
    u8 phase248;
    u8 unknown_11[0x7];
    Object_2 nonce268;
};
static_assert(sizeof(Session) == 0x20);
struct SessionMessage26 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage26) == 0x18);
#pragma pack(pop)
}
