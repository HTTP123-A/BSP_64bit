// xsharedbce780_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbce780_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x8];
    Ref<Object_2> field_14;
    u8 unknown_18[0x74];
    u32 field_8C;
    u8 unknown_90[0x8F0];
    u32 field_980;
    u8 unknown_984[0xD2C];
    u16 field_16B0;
    u8 unknown_16B2[0x2];
    s32 field_16B4;
};
static_assert(sizeof(Object_1) == 0x16B8);
struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_3 {
    u8 unknown_0[0xD67834];
    u8 field_D67834;
    u8 unknown_D67835[0x3];
};
static_assert(sizeof(Object_3) == 0xD67838);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<u8> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0x1678];
    Ref<u8> field_1690;
    u8 unknown_1694[0x4];
    u32 field_1698;
    Ref<u16> field_169C;
    u8 unknown_16A0[0xC];
    s32 field_16AC;
    u16 field_16B0;
    u8 unknown_16B2[0x2];
    s32 field_16B4;
};
static_assert(sizeof(Object_4) == 0x16B8);
struct Object_5 {
    u8 unknown_0[0x400];
    u16 field_400;
    u16 field_402;
};
static_assert(sizeof(Object_5) == 0x404);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0xD67E08];
    u8 field_D67E08;
    u8 unknown_D67E09[0x3];
};
static_assert(sizeof(Object_7) == 0xD67E0C);
struct Object_8 {
    u8 unknown_0[0xD68008];
    u8 field_D68008;
    u8 unknown_D68009[0x3];
};
static_assert(sizeof(Object_8) == 0xD6800C);
#pragma pack(pop)
}
