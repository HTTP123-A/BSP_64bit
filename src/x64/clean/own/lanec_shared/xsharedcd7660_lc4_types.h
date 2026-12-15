// xsharedcd7660_lc4_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedcd7660_lc4 {
#pragma pack(push, 1)
struct TypeId;
struct Object_2;

struct TypeId {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TypeId) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
