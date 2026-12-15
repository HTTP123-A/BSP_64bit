// xnetwork75be60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75be60e {
#pragma pack(push, 1)
struct SessionMessage78;
struct BitCursor;
struct SessionMessage79;
struct PlaneSquadron;
struct SessionMessage85;
struct Object_6;
struct SessionMessage99;
struct SessionMessage100;

struct SessionMessage78 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
};
static_assert(sizeof(SessionMessage78) == 0x28);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage79 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
};
static_assert(sizeof(SessionMessage79) == 0x24);
struct PlaneSquadron {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x7];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u32 field_20;
};
static_assert(sizeof(PlaneSquadron) == 0x24);
struct SessionMessage85 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    u8 field_34;
    u8 unknown_35[0x3];
};
static_assert(sizeof(SessionMessage85) == 0x38);
struct Object_6 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_6) == 0x18F0);
struct SessionMessage99 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(SessionMessage99) == 0x24);
struct SessionMessage100 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(SessionMessage100) == 0x24);
#pragma pack(pop)
}
