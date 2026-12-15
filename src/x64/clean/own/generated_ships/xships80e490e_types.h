// xships80e490e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships80e490e {
#pragma pack(push, 1)
struct UnitInstance;
struct BSP;

struct UnitInstance {
    u8 unknown_0[0x1018];
    s32 field_1018;
};
static_assert(sizeof(UnitInstance) == 0x101C);
struct BSP {
    u8 unknown_0[0x4F8];
    s32 field_4F8;
};
static_assert(sizeof(BSP) == 0x4FC);
#pragma pack(pop)
}
