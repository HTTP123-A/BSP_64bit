// xshared8e253f_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared8e253f_lc3 {
#pragma pack(push, 1)
struct Object_1;

struct Object_1 {
    u8 unknown_0[0x8];
    Ref<u8> field_8;
    Ref<u8> field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    u8 unknown_18[0x4C];
    s32 field_64;
    s32 field_68;
    s32 field_6C;
};
static_assert(sizeof(Object_1) == 0x70);
#pragma pack(pop)
}
