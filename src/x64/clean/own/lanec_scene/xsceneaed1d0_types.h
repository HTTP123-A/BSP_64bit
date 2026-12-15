// xsceneaed1d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneaed1d0 {
#pragma pack(push, 1)
struct TerrainBlock;

struct TerrainBlock {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
};
static_assert(sizeof(TerrainBlock) == 0x24);
#pragma pack(pop)
}
