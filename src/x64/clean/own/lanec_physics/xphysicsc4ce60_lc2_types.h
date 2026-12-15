// xphysicsc4ce60_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4ce60_lc2 {
#pragma pack(push, 1)
struct DynSap;
struct Object_2;
struct Object_3;

struct DynSap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DynSap) == 0x4);
struct Object_2 {
    Ref<DynSap> dynSap_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0xF];
    u8 field_2C;
    u8 unknown_2D[0x3];
    Ref<s32> field_30;
    u32 field_34;
    s32 field_38;
};
static_assert(sizeof(Object_2) == 0x3C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
#pragma pack(pop)
}
