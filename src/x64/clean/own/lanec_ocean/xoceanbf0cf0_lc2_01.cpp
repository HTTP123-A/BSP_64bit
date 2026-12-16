// xoceanbf0cf0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanbf0cf0_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xoceanbf0cf0_lc2 {
namespace {
// BF0CF0
// to polish: 2 places without a name
void RandomState_Seed(RandomState* self, u32 seed) {
    part<s32>(self->index, 4) = seed | 1;
    part<s32>(self->index, 0) = 1;
    for (;;) {
        auto* object = as<Object_2>(advance(self, part<s32>(self->index, 0) * 4));
        object->field_4 = object->field_0 * 69069;
        ++part<s32>(self->index, 0);
        if (u32(part<s32>(self->index, 0)) >= 624u) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_RandomState_Seed), "lanec_ocean", "RandomState_Seed", GAME_MEMBER(RandomState_Seed)},
};
extern "C" const x32::Fn k3a_00BF0CF0 = GAME_MEMBER(RandomState_Seed); extern "C" void k3_00BF0CF0(x32::Cpu& c) { k3a_00BF0CF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
