// xscenebf3930_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenebf3930_lc2 {
#pragma pack(push, 1)
struct PhysicalStreamPool;

struct PhysicalStreamPool {
    Ref<s32> physical;
    s32 pool0109dc28;
};
static_assert(sizeof(PhysicalStreamPool) == 0x8);
#pragma pack(pop)
}
