// xnetwork650390e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork650390e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage161;
struct BitCursor;
struct Object_4;
struct SessionMessage130;
struct Object_6;
struct SessionMessage167;
struct SessionMessageA8;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct SessionMessage161 {
    u8 unknown_0[0x1C];
    Object_2 field_1C;
    u8 unknown_1D[0x3];
    Object_2 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage161) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_4 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_4) == 0xC);
struct SessionMessage130 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    Object_2 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    s32 field_24;
    u16 field_28;
    u8 unknown_2A[0x2];
    s32 field_2C;
};
static_assert(sizeof(SessionMessage130) == 0x30);
struct Object_6 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_6) == 0x178);
struct SessionMessage167 {
    u8 unknown_0[0x1C];
    Object_2 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    Object_2 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessage167) == 0x28);
struct SessionMessageA8 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessageA8) == 0x28);
#pragma pack(pop)
}
