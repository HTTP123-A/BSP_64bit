// xphysicsc35160_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc35160_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0xEA68];
    Ref<Object_2> field_EA68;
    u8 unknown_EA6C[0x8];
    s32 field_EA74;
    s32 field_EA78;
    s32 field_EA7C;
    s32 field_EA80;
    s32 field_EA84;
    s32 field_EA88;
    s32 field_EA8C;
    s32 field_EA90;
    s32 field_EA94;
    s32 field_EA98;
    s32 field_EA9C;
    s32 field_EAA0;
    s32 field_EAA4;
    s32 field_EAA8;
    s32 field_EAAC;
    s32 field_EAB0;
    s32 field_EAB4;
    s32 field_EAB8;
    s32 field_EABC;
};
static_assert(sizeof(Object_1) == 0xEAC0);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
