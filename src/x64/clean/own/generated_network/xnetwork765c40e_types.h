// xnetwork765c40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork765c40e {
#pragma pack(push, 1)
struct SessionMessage33;
struct SessionMessage34;
struct Object_4;
struct SessionMessage08;
struct BitCursor;
struct SessionMessage24;

struct SessionMessage33 {
    s32 field_0;
    u8 unknown_4[0x14];
    String field_18;
    u8 unknown_20[0x8];
    String field_28;
    String field_30;
};
static_assert(sizeof(SessionMessage33) == 0x38);
struct SessionMessage34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    String field_18;
    String field_20;
    s32 field_28;
};
static_assert(sizeof(SessionMessage34) == 0x2C);
struct Object_4 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_4) == 0x18F0);
struct SessionMessage08 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    String field_18;
    String field_20;
};
static_assert(sizeof(SessionMessage08) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage24 {
    s32 slots;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 strings;
    s32 fallback00e17669;
    s32 field_1C;
};
static_assert(sizeof(SessionMessage24) == 0x20);
#pragma pack(pop)
}
