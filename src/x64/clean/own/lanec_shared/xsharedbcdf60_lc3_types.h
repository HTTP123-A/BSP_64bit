// xsharedbcdf60_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbcdf60_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_2;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;

struct Object_1 {
    Ref<Object_5> field_0;
    s32 field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_2 {
    u8 unknown_0[0xB34];
    u8 items_B34[2];
    u16 items_B36[15];
    u8 items_B54[4];
    u8 unknown_B58[0x8F4];
    s32 field_144C;
    u8 unknown_1450[0x250];
    s32 field_16A0;
    s32 field_16A4;
};
static_assert(sizeof(Object_2) == 0x16A8);
struct Object_5 {
    u8 unknown_0[0x2];
    u8 items_2[4];
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_7> field_0;
    Ref<s32> field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_9 {
    u16 field_0;
    u8 unknown_2[0x2];
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_8 {
    u8 unknown_0[0x2];
    u16 field_2;
    u8 unknown_4[0x2];
    Object_9 field_6;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_10 {
    u8 unknown_0[0xAB4];
    u16 field_AB4;
    u8 unknown_AB6[0x2];
    u16 field_AB8;
    u8 unknown_ABA[0x2];
    u16 field_ABC;
    u8 unknown_ABE[0x2];
};
static_assert(sizeof(Object_10) == 0xAC0);
#pragma pack(pop)
}
