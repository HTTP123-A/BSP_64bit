// xscenebf2c40_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebf2c40_lc2 {
#pragma pack(push, 1)
struct Object_2;
struct ErrorReporter;
struct Object_3;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct ErrorReporter {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 unknown_9[0x3];
    Object_2 field_C;
};
static_assert(sizeof(ErrorReporter) == 0x18);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_3) == 0x20);
#pragma pack(pop)
}
