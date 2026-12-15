// xnetwork5f9660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5f9660e {
#pragma pack(push, 1)
struct SessionMessage81;
struct SessionMessage160;
struct BitCursor;
struct SessionMessage148;
struct SessionMessage161;

struct SessionMessage81 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage81) == 0x20);
struct SessionMessage160 {
    s32 type;
    s32 vtable;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    s32 field_1C;
};
static_assert(sizeof(SessionMessage160) == 0x20);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage148 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage148) == 0x20);
struct SessionMessage161 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(SessionMessage161) == 0x24);
#pragma pack(pop)
}
