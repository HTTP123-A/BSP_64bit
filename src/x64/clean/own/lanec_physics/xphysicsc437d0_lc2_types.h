// xphysicsc437d0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc437d0_lc2 {
#pragma pack(push, 1)
struct Dyn;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct Dyn {
    u8 unknown_0[0xEA6C];
    s32 field_EA6C;
    u8 unknown_EA70[0xC];
    Ref<Object_5> field_EA7C;
    u8 unknown_EA80[0x4];
    s32 field_EA84;
    Ref<s32> field_EA88;
    u8 unknown_EA8C[0x28];
    Ref<Object_2> field_EAB4;
    Ref<Object_4> field_EAB8;
    u8 unknown_EABC[0x8];
    s32 field_EAC4;
};
static_assert(sizeof(Dyn) == 0xEAC8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
#pragma pack(pop)
}
