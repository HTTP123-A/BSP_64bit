// xshipsc32860_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc32860_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0x20];
    float field_20;
};
static_assert(sizeof(Object_1) == 0x24);
struct Object_2 {
    Ref<Object_1> field_0;
    Ref<Object_1> field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
#pragma pack(pop)
}
