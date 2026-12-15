// xphysicsc4cbb0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4cbb0_lc2 {
#pragma pack(push, 1)
struct SAPBroadPhaseManager_Dyn;
struct Object_2;

struct SAPBroadPhaseManager_Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SAPBroadPhaseManager_Dyn) == 0x4);
struct Object_2 {
    u8 unknown_0[0x2C];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(Object_2) == 0x30);
#pragma pack(pop)
}
