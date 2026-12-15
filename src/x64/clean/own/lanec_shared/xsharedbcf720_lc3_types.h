// xsharedbcf720_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbcf720_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0x8];
    Ref<u8> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0x4];
    u8 field_1C;
    u8 unknown_1D[0x5F];
    s32 field_7C;
    u8 unknown_80[0xC];
    u32 field_8C;
    u8 unknown_90[0x8F0];
    u32 field_980;
    u8 unknown_984[0x18C];
    u32 field_B10;
    s32 field_B14;
    u8 unknown_B18[0x4];
    u32 field_B1C;
    s32 field_B20;
    u8 unknown_B24[0xB7C];
    s32 field_16A0;
    s32 field_16A4;
    u8 unknown_16A8[0x8];
    u16 field_16B0;
    u8 unknown_16B2[0x2];
    s32 field_16B4;
};
static_assert(sizeof(Object_1) == 0x16B8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
#pragma pack(pop)
}
