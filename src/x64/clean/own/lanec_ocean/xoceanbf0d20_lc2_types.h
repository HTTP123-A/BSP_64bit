// xoceanbf0d20_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xoceanbf0d20_lc2 {
#pragma pack(push, 1)
struct RandomState;
struct Object_2;

struct RandomState {
    u32 index;
    u32 words[1];
    u32 items_8[1];
    u8 unknown_C[0x628];
    u32 field_634;
    u32 items_638[1];
    u8 unknown_63C[0x384];
    u32 field_9C0;
};
static_assert(sizeof(RandomState) == 0x9C4);
struct Object_2 {
    u32 items_0[2];
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
