// xphysicsc4d370_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4d370_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Ref<Object_3>> field_8;
    Ref<Object_2> field_C;
    u8 unknown_10[0x8];
    Ref<Object_4> field_18;
    u8 unknown_1C[0x8];
    Ref<s32> field_24;
    u32 field_28;
    u32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_1) == 0x38);
struct Object_2 {
    s32 items_0[1];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 items_0[1];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
