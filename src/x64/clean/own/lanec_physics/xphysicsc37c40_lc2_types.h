// xphysicsc37c40_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc37c40_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;

struct Object_2 {
    Ref<Object_4> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_1 {
    u8 unknown_0[0xC];
    Object_2 field_C;
    u8 unknown_14[0xEA58];
    Ref<Object_3> field_EA6C;
    u8 unknown_EA70[0x50];
    s32 field_EAC0;
};
static_assert(sizeof(Object_1) == 0xEAC4);
struct Object_3 {
    u8 unknown_0[0xC];
    u8 items_C[1];
    u8 unknown_D[0xB];
    u8 items_18[1];
    u8 unknown_19[0xB];
    u8 items_24[1];
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    u8 unknown_8[0x50];
    s32 field_58;
};
static_assert(sizeof(Object_4) == 0x5C);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x20];
    float field_20;
    u8 unknown_24[0x8];
    Vec3 field_2C;
};
static_assert(sizeof(Object_7) == 0x38);
#pragma pack(pop)
}
