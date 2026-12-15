// xsharedbccdc0_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbccdc0_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0xB54];
    s32 items_B54[1];
    s32 items_B58[574];
    u8 items_1450[1];
    u8 unknown_1451[0x3];
};
static_assert(sizeof(Object_1) == 0x1454);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
