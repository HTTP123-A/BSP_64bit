// xscriptbcf3c0_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptbcf3c0_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0x8C];
    u32 field_8C;
    u8 unknown_90[0x8F0];
    u32 field_980;
    u8 unknown_984[0x190];
    s32 field_B14;
    u8 unknown_B18[0x8];
    s32 field_B20;
    u8 unknown_B24[0x4];
    u32 field_B28;
    u8 unknown_B2C[0xB74];
    s32 field_16A0;
};
static_assert(sizeof(Object_1) == 0x16A4);
struct Object_2 {
    u8 unknown_0[0xD67831];
    u8 field_D67831;
    u8 field_D67832;
    u8 field_D67833;
    u8 field_D67834;
    u8 unknown_D67835[0x3];
};
static_assert(sizeof(Object_2) == 0xD67838);
#pragma pack(pop)
}
