// xphysicsc321b0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc321b0_lc2 {
#pragma pack(push, 1)
struct Dyn;
struct Object_2;

struct Dyn {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    s32 field_8;
    u8 unknown_C[0x2C];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Dyn) == 0x44);
struct Object_2 {
    Ref<Dyn> dyn_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
