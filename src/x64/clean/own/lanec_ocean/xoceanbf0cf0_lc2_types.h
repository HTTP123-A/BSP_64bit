// xoceanbf0cf0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xoceanbf0cf0_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct RandomState;

struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct RandomState {
    u8 index[8];
};
static_assert(sizeof(RandomState) == 0x8);
#pragma pack(pop)
}
