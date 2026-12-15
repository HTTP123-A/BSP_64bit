// xphysicsc40a30_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc40a30_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;

struct Object_2 {
    u32 field_0;
    u32 field_4;
    Ref<Object_2> field_8;
    Ref<Object_2> field_C;
    s32 field_10;
    u8 unknown_14[0x3E68];
    s32 field_3E7C;
};
static_assert(sizeof(Object_2) == 0x3E80);
struct Object_1 {
    u8 unknown_0[0x28];
    Ref<s32> field_28;
    u32 field_2C;
    u32 field_30;
    Ref<Object_2> field_34;
    u8 unknown_38[0x10];
    Object_2 field_48;
};
static_assert(sizeof(Object_1) == 0x3EC8);
struct Object_3 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
#pragma pack(pop)
}
