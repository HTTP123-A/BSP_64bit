// xphysicsc33510_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc33510_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;

struct Object_1 {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_2> field_8;
    Ref<Object_4> field_C;
    s32 field_10;
    s32 field_14;
    Ref<Object_3> field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_1) == 0x24);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 items_0[1];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 items_0[1];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
