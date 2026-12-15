// xoceanbf0df0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xoceanbf0df0_lc2 {
#pragma pack(push, 1)
struct RandomState;

struct RandomState {
    u32 index;
    u32 words[1];
    u8 unknown_8[0x9BC];
    u8 guardAllowed;
    u8 guardEnabled;
    u8 unknown_9C6[0x2];
};
static_assert(sizeof(RandomState) == 0x9C8);
#pragma pack(pop)
}
