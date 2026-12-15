// xphysicsc42ed0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc42ed0_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;

struct Object_1 {
    u8 unknown_0[0xEA6C];
    s32 field_EA6C;
    u8 unknown_EA70[0x28];
    Ref<Object_3> field_EA98;
    s32 field_EA9C;
    s32 field_EAA0;
    Ref<s32> field_EAA4;
    Ref<Object_9> field_EAA8;
    Ref<Object_8> field_EAAC;
    Ref<float> field_EAB0;
    Ref<Object_10> field_EAB4;
    u8 unknown_EAB8[0x4];
    Ref<Object_2> field_EABC;
    u8 unknown_EAC0[0x4];
    s32 field_EAC4;
};
static_assert(sizeof(Object_1) == 0xEAC8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x1C];
    u32 field_30;
};
static_assert(sizeof(Object_6) == 0x34);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x14];
    u32 field_30;
};
static_assert(sizeof(Object_7) == 0x34);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
