// xmission97e2f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission97e2f0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_1 {
    Ref<Object_1> field_0;
    u8 unknown_4[0x4];
    Ref<Object_1> field_8;
    u8 unknown_C[0x4];
    Object_2 field_10;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_1) == 0x20);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    Ref<Object_3> field_8;
    u32 field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_3) == 0x24);
#pragma pack(pop)
}
