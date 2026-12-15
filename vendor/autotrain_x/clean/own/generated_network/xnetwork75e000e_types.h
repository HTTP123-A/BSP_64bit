// xnetwork75e000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75e000e {
#pragma pack(push, 1)
struct Object_2;
struct Object_4;
struct Object_3;
struct SessionMessage23;
struct Object_5;
struct BitCursor;
struct SessionMessage30;
struct Session;
struct SessionMessage31;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_4 {
    s32 field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_3 {
    s32 field_0;
    Object_4 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SessionMessage23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_2 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    Object_3 field_18;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(SessionMessage23) == 0x50);
struct Object_5 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_5) == 0x18F0);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage30) == 0x18);
struct Session {
    u8 unknown_0[0x10];
    Object_2 phase248;
    u8 unknown_11[0x7];
    Object_3 nonce268;
};
static_assert(sizeof(Session) == 0x20);
struct SessionMessage31 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_2 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    Object_3 field_18;
};
static_assert(sizeof(SessionMessage31) == 0x20);
#pragma pack(pop)
}
