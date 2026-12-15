// xsharedbce270_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbce270_lc3 {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;

struct Object_2 {
    u16 field_0;
    u8 unknown_2[0x2];
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_1 {
    u8 unknown_0[0x2];
    u16 field_2;
    u8 unknown_4[0x2];
    Object_2 field_6;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<u8> field_8;
    u8 unknown_C[0x8];
    s32 field_14;
    u8 unknown_18[0xA9C];
    u16 field_AB4;
    u16 field_AB6;
    u16 field_AB8;
    u16 field_ABA;
    u16 field_ABC;
    u16 field_ABE;
    u8 unknown_AC0[0xBF0];
    u16 field_16B0;
    u8 unknown_16B2[0x2];
    s32 field_16B4;
};
static_assert(sizeof(Object_3) == 0x16B8);
#pragma pack(pop)
}
