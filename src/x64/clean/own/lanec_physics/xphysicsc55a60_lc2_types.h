// xphysicsc55a60_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc55a60_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct SAPBroadPhaseManager_Dyn;
struct DynSap;
struct Object_4;
struct Object_5;

struct Object_2 {
    u8 unknown_0[0x3C];
    Ref<Object_2> field_3C;
    Ref<Object_2> field_40;
    s32 field_44;
    Ref<s32> field_48;
    u32 field_4C;
    u32 field_50;
    Ref<Object_2> field_54;
    u8 unknown_58[0x10944];
    s32 field_1099C;
};
static_assert(sizeof(Object_2) == 0x109A0);
struct SAPBroadPhaseManager_Dyn {
    u8 unknown_0[0x5C];
    Ref<s32> field_5C;
    u32 field_60;
    u32 field_64;
    Ref<Object_2> field_68;
    u8 unknown_6C[0x44];
    Object_2 field_B0;
};
static_assert(sizeof(SAPBroadPhaseManager_Dyn) == 0x10A50);
struct DynSap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DynSap) == 0x4);
struct Object_4 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x3C];
    u32 field_44;
};
static_assert(sizeof(Object_4) == 0x48);
struct Object_5 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x3C];
    u32 field_44;
};
static_assert(sizeof(Object_5) == 0x48);
#pragma pack(pop)
}
