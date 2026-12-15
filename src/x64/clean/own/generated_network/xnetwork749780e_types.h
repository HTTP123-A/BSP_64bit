// xnetwork749780e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork749780e {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct BitCursor;
struct Object_7;
struct Object_8;

struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u16 direction;
    u16 field_1E;
    u8 unknown_20[0xF4];
    u32 field_114;
    u8 unknown_118[0x14];
    u16 field_12C;
    u16 field_12E;
    s32 field_130;
};
static_assert(sizeof(SessionMessage) == 0x134);
struct Object_2 {
    u8 unknown_0[0x538];
    Ref<Object_5> field_538;
};
static_assert(sizeof(Object_2) == 0x53C);
struct Object_3 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_3) == 0x178);
struct Object_4 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_4) == 0x178);
struct Object_5 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_5) == 0x74);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_7 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_7) == 0x178);
struct Object_8 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_8) == 0x178);
#pragma pack(pop)
}
