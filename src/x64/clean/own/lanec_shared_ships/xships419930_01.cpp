// xships419930_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships419930_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout419930 {
namespace {
// 956150
void ShipClass_ReleaseThreeVectors(Object_24* self) {
    const s32 value_24 = self->field_24;
    if (value_24 != 0) exe::free(value_24);
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_956150), "lanec_shared_ships", "ShipClass_ReleaseThreeVectors", GAME_MEMBER(ShipClass_ReleaseThreeVectors)},
};
extern "C" const x32::Fn k3a_00956150 = GAME_MEMBER(ShipClass_ReleaseThreeVectors); extern "C" void k3_00956150(x32::Cpu& c) { k3a_00956150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
