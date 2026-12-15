// xnetwork728ff0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork728ff0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_4;
struct Object_3;
struct SessionMessage;
struct BitCursor;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct SessionMessage53;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_4 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_3 {
    u16 field_0;
    u8 items_2[3];
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_3) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 name;
    Object_2 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    s32 field_24;
    s32 field_28;
    Object_2 position;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    u16 field_38;
    Object_2 field_3A;
    u8 unknown_3B[0xD5];
    u8 field_110;
    u8 field_111;
    u8 items_112[5];
    u8 unknown_117[0x1];
    float field_118;
    float field_11C;
    u8 field_120;
    u8 unknown_121[0x3];
};
static_assert(sizeof(SessionMessage) == 0x124);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x38C];
    s32 field_38C;
    u8 unknown_390[0x28];
    u8 field_3B8;
    u8 unknown_3B9[0x3];
};
static_assert(sizeof(Object_7) == 0x3BC);
struct Object_8 {
    u8 unknown_0[0x3A8];
    Ref<Object_9> field_3A8;
    s32 field_3AC;
    u8 unknown_3B0[0x8];
    u8 field_3B8;
    u8 unknown_3B9[0x43];
    u8 field_3FC;
    u8 unknown_3FD[0x8B];
    float field_488;
    float field_48C;
};
static_assert(sizeof(Object_8) == 0x490);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct SessionMessage53 {
    s32 slots;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x7];
    String fallback00e17669;
};
static_assert(sizeof(SessionMessage53) == 0x20);
#pragma pack(pop)
}
