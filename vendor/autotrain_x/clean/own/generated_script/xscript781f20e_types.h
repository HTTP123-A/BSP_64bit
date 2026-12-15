// xscript781f20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript781f20e {
#pragma pack(push, 1)
struct Object_1;
struct BSP;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct BSP {
    u8 unknown_0[0x384];
    s32 field_384;
};
static_assert(sizeof(BSP) == 0x388);
#pragma pack(pop)
}
