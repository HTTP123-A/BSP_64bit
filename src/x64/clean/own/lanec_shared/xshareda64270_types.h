// xshareda64270_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshareda64270 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct Object_1 {
    u8 field_0;
};
static_assert(sizeof(Object_1) == 0x1);
struct Object_2 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_2) == 0x2);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
    Ref<Object_5> field_C;
    u8 unknown_10[0x4];
    Ref<Object_4> field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    Ref<Object_5> field_20;
    s32 field_24;
    Ref<Object_4> field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_3) == 0x34);
struct Object_4 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<void> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x134];
    u32 field_140;
};
static_assert(sizeof(Object_5) == 0x144);
#pragma pack(pop)
}
