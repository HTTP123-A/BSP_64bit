// xphysicsc4cbf0_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4cbf0_lc2 {
#pragma pack(push, 1)
struct DynSap;

struct DynSap {
    u8 unknown_0[0x2C];
    u8 field_2C;
    u8 unknown_2D[0x167];
    Ref<Ref<DynSap>> field_194;
    u32 field_198;
};
static_assert(sizeof(DynSap) == 0x19C);
#pragma pack(pop)
}
