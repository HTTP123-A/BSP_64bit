// xnetwork763930e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork763930e {
#pragma pack(push, 1)
struct SessionMessage64;
struct Object_2;
struct SessionMessage63;
struct SessionMessage;
struct Object_5;
struct Object_6;
struct BitCursor;

struct SessionMessage64 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(SessionMessage64) == 0x18);
struct Object_2 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_2) == 0x18F0);
struct SessionMessage63 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(SessionMessage63) == 0x14);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    s32 mode;
    s32 source;
    u8 kind;
    u8 unknown_11[0x3];
    s32 sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    s32 field_24;
    u16 field_28;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(SessionMessage) == 0x2C);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
