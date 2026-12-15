// xphysicsc40900_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc40900_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct DynSap;
struct Object_3;
struct Object_5;
struct Object_4;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct DynSap {
    u8 items_0[4];
    u8 unknown_4[0x4];
    u32 items_8[1];
};
static_assert(sizeof(DynSap) == 0xC);
struct Object_3 {
    u8 unknown_0[0x20];
    u16 items_20[1];
    u8 unknown_22[0x4];
    u16 items_26[1];
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_5 {
    u32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_4 {
    Object_5 items_0[1];
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
