// xnetwork75cfe0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75cfe0e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage05;
struct Object_3;
struct BitCursor;
struct SessionMessage14;
struct Session;
struct SessionMessage17;
struct SessionMessage13;
struct SessionMessage04;

struct Object_2 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SessionMessage05 {
    s32 slots;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 numeric;
    u8 field_18;
    u8 field_19;
    u32 field_1A;
    u8 unknown_1E[0x1D];
    u8 field_3B;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
    s32 field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    u32 field_48;
    s32 field_4C;
    Object_2 field_50;
};
static_assert(sizeof(SessionMessage05) == 0x58);
struct Object_3 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_3) == 0x18F0);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(SessionMessage14) == 0x1C);
struct Session {
    u8 unknown_0[0x10];
    u8 phase248;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Session) == 0x14);
struct SessionMessage17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage17) == 0x18);
struct SessionMessage13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage13) == 0x18);
struct SessionMessage04 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage04) == 0x18);
#pragma pack(pop)
}
