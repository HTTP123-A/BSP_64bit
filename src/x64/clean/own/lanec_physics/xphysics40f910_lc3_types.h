// xphysics40f910_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics40f910_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x8];
    Ref<Object_1> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
#pragma pack(pop)
}
