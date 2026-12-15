// xphysicsc410e0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc410e0_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct DynMath;
struct Object_3;

struct Object_1 {
    u8 unknown_0[0x8];
    Ref<Ref<Object_3>> field_8;
    Ref<s32> field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct DynMath {
    float field_0;
};
static_assert(sizeof(DynMath) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
