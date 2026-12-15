// xphysicsc55d30_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc55d30_lc2 {
#pragma pack(push, 1)
struct SAPRadixBroadPhaseManager_Dyn;
struct Object_2;
struct Object_3;

struct SAPRadixBroadPhaseManager_Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SAPRadixBroadPhaseManager_Dyn) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_3) == 0x20);
#pragma pack(pop)
}
