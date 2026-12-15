// xscenebf19e0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebf19e0_lc2 {
#pragma pack(push, 1)
struct ErrorContextMap;
struct Object_2;
struct Object_3;
struct Object_4;

struct ErrorContextMap {
    u8 unknown_0[0x4];
    Ref<Object_4> head;
};
static_assert(sizeof(ErrorContextMap) == 0x8);
struct Object_2 {
    Ref<ErrorContextMap> errorContextMap_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<ErrorContextMap> errorContextMap_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u32 field_C;
    u8 unknown_10[0xD];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_4) == 0x20);
#pragma pack(pop)
}
