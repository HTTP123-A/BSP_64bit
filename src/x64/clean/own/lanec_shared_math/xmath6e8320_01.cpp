// xmath6e8320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmath6e8320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout6e8320 {
namespace {
// 722C20
void Vector3f_AccumulateAbsScaled(Vector3f* self, float x1, float x2, float x3, float x4) {
    self->field_0 = std::fabs(x1) * x4 + self->field_0;
    self->field_4 = std::fabs(x2) * x4 + self->field_4;
    self->field_8 = x4 * std::fabs(x3) + self->field_8;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::Vector3f_AccumulateAbsScaled), "lanec_shared_math", "Vector3f_AccumulateAbsScaled", GAME_MEMBER(Vector3f_AccumulateAbsScaled)},
};
const bool installed = install(rows);
}  // namespace
}
