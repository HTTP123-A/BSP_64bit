// xsceneb871e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb871e0 {
#pragma pack(push, 1)
struct GroupFactory;
struct Object_2;
struct Object_3;

struct GroupFactory {
    s32 field_0;
};
static_assert(sizeof(GroupFactory) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
#pragma pack(pop)
}
