// xsharedbcbc10_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbcbc10_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;

struct Object_1 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x20];
    u32 field_24;
    u8 unknown_28[0x4];
    u32 field_2C;
    Ref<Object_6> field_30;
    s32 field_34;
    Ref<u16> field_38;
    Ref<u16> field_3C;
    s32 field_40;
    s32 field_44;
    u8 unknown_48[0x4];
    u32 field_4C;
    u32 field_50;
    s32 field_54;
    u32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    u32 field_6C;
    u32 field_70;
    u8 unknown_74[0x4];
    u32 field_78;
    u8 unknown_7C[0x4];
    s32 field_80;
    u8 unknown_84[0x160C];
    Ref<u8> field_1690;
    s32 field_1694;
    s32 field_1698;
    Ref<u16> field_169C;
};
static_assert(sizeof(Object_1) == 0x16A0);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    Ref<Object_5> field_1C;
    u8 unknown_20[0x10];
    s32 field_30;
};
static_assert(sizeof(Object_4) == 0x34);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 items_0[1];
    u8 unknown_1[0x1];
    u8 items_2[1];
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_7) == 0x2);
#pragma pack(pop)
}
