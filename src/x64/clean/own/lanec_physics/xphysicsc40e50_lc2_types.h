// xphysicsc40e50_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc40e50_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0x30];
    Ref<Object_2> field_30;
    u32 field_34;
    u32 field_38;
};
static_assert(sizeof(Object_1) == 0x3C);
struct Object_2 {
    s32 items_0[1];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
