// xphysicsc41190_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc41190_lc2 {
#pragma pack(push, 1)
struct DynRing;
struct Object_2;

struct DynRing {
    u8 unknown_0[0x8];
    Ref<Ref<Object_2>> field_8;
    Ref<s32> field_C;
    u8 unknown_10[0x8];
    Ref<s32> field_18;
    u8 unknown_1C[0x14];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(DynRing) == 0x38);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
