// xphysicsc32000_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc32000_lc2 {
#pragma pack(push, 1)
struct Object;

struct Object {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object) == 0xC);
#pragma pack(pop)
}
