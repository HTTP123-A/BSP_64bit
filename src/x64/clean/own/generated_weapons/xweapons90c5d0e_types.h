// xweapons90c5d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons90c5d0e {
#pragma pack(push, 1)
struct ScoreTable;
struct Object_3;
struct Object_4;

struct ScoreTable {
    u8 unknown_0[0x1428];
    u32 field_1428;
    u8 unknown_142C[0x38];
    float field_1464;
};
static_assert(sizeof(ScoreTable) == 0x1468);
struct Object_3 {
    float field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<float> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
