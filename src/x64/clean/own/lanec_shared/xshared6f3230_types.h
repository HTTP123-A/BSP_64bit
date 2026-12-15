// xshared6f3230_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6f3230 {
#pragma pack(push, 1)
struct CommandBuilding;
struct LandFort;

struct CommandBuilding {
    s32 word18;
};
static_assert(sizeof(CommandBuilding) == 0x4);
struct LandFort {
    u8 unknown_0[0x72C];
    u32 field_72C;
};
static_assert(sizeof(LandFort) == 0x730);
#pragma pack(pop)
}
