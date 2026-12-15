// xships6f9c40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6f9c40e {
#pragma pack(push, 1)
struct ConvexHullArrays;
struct ConvexHullArrays2;

struct ConvexHullArrays {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ConvexHullArrays) == 0x1C);
struct ConvexHullArrays2 {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ConvexHullArrays2) == 0x1C);
#pragma pack(pop)
}
