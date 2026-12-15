// xphysicsc4cc90_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4cc90_lc2 {
#pragma pack(push, 1)
struct SAPBroadPhaseManager_Dyn;
struct Object_2;
struct Object_3;
struct Object_4;

struct SAPBroadPhaseManager_Dyn {
    u8 unknown_0[0x68];
    Ref<Object_2> field_68;
    u8 unknown_6C[0x88];
    s32 field_F4;
    u8 unknown_F8[0xC];
    Ref<Object_2> field_104;
    u8 unknown_108[0x88];
    s32 field_190;
    Ref<Object_3> field_194;
    s32 field_198;
};
static_assert(sizeof(SAPBroadPhaseManager_Dyn) == 0x19C);
struct Object_2 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0xF];
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    u8 unknown_34[0x8];
    Ref<Object_4> field_3C;
    Ref<Object_2> field_40;
};
static_assert(sizeof(Object_2) == 0x44);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x40];
    Ref<Object_2> field_40;
};
static_assert(sizeof(Object_4) == 0x44);
#pragma pack(pop)
}
