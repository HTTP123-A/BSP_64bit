// xscenebe7cb0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebe7cb0 {
#pragma pack(push, 1)
struct Object_2;
struct StructuredReader;

struct Object_2 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_2) == 0x54);
struct StructuredReader {
    u8 unknown_0[0x10];
    Object_2 field_10;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
};
static_assert(sizeof(StructuredReader) == 0x70);
#pragma pack(pop)
}
