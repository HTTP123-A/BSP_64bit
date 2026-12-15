// xnetwork75c950e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork75c950e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage82;
struct BitCursor;
struct SessionMessage83;
struct Object_5;
struct SessionMessage15;
struct Object_8;
struct SessionMessage16;
struct SessionMessage03;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct SessionMessage82 {
    u8 unknown_0[0x10];
    Object_2 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
    u32 field_1C;
    u32 field_20;
};
static_assert(sizeof(SessionMessage82) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage83 {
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
};
static_assert(sizeof(SessionMessage83) == 0x20);
struct Object_5 {
    u8 unknown_0[0x18CC];
    s32 items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_5) == 0x18F0);
struct SessionMessage15 {
    s32 bytes;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_2 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(SessionMessage15) == 0x1C);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct SessionMessage16 {
    s32 slots;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 numeric;
    Object_8 field_18;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
};
static_assert(sizeof(SessionMessage16) == 0x78);
struct SessionMessage03 {
    s32 slots;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_2 field_10;
    u8 unknown_11[0x3];
    s32 numeric;
    s32 maximumFloat00d7a248;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(SessionMessage03) == 0x24);
#pragma pack(pop)
}
