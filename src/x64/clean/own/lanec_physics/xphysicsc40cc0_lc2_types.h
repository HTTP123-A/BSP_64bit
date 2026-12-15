// xphysicsc40cc0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc40cc0_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct Object_1 {
    u8 unknown_0[0x20];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_1) == 0x24);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x20];
    u16 field_20;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_5) == 0x24);
#pragma pack(pop)
}
