// xphysicsc5a850_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc5a850_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct SAPBroadPhaseManager_Dyn;

struct Object_2 {
    u8 unknown_0[0x40];
    Ref<Object_2> field_40;
};
static_assert(sizeof(Object_2) == 0x44);
struct SAPBroadPhaseManager_Dyn {
    u8 unknown_0[0xAC];
    Ref<Object_2> field_AC;
    Object_2 field_B0;
    u8 unknown_F4[0xA4];
    u32 field_198;
};
static_assert(sizeof(SAPBroadPhaseManager_Dyn) == 0x19C);
#pragma pack(pop)
}
