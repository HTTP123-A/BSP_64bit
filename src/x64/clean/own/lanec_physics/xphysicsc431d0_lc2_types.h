// xphysicsc431d0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc431d0_lc2 {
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
struct Object_11;

struct Object_1 {
    u8 unknown_0[0xEA6C];
    s32 field_EA6C;
    u8 unknown_EA70[0xC];
    Ref<Object_7> field_EA7C;
    s32 field_EA80;
    s32 field_EA84;
    Ref<s32> field_EA88;
    Ref<Object_11> field_EA8C;
    Ref<Object_10> field_EA90;
    Ref<Object_3> field_EA94;
    u8 unknown_EA98[0x1C];
    Ref<Object_5> field_EAB4;
    Ref<Object_6> field_EAB8;
    u8 unknown_EABC[0x8];
    s32 field_EAC4;
};
static_assert(sizeof(Object_1) == 0xEAC8);
struct Object_2 {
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
static_assert(sizeof(Object_2) == 0x34);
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
    u8 unknown_14[0x1C];
    u32 field_30;
};
static_assert(sizeof(Object_4) == 0x34);
struct Object_5 {
    u8 items_0[1];
};
static_assert(sizeof(Object_5) == 0x1);
struct Object_6 {
    u8 items_0[1];
};
static_assert(sizeof(Object_6) == 0x1);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_9) == 0x30);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
#pragma pack(pop)
}
