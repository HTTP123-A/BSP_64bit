// xmath785f90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmath785f90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout785f90e {
namespace {
// 7862C0
void SmoothedRemainderTriplet_Update(SmoothedRemainderTriplet* self, float first, float second) {
    if (0.0f > first) {
        first = 0.0f;
    }
    else if (first > 1.0f) first = 1.0f;
    if (0.0f > second) {
        second = 0.0f;
    }
    else if (second > 1.0f) second = 1.0f;
    self->field_0 = first;
    self->field_4 = second;
    float x = 1.0f - (second + first);
    if (0.0f > x) x = 0.0f;
    const float x_8 = self->field_8;
    if (!(x >= x_8)) {
        self->field_8 = x_8 * 0.92f + x * 0.08f;
        return;
    }
    self->field_8 = x_8 * 0.96f + x * 0.04f;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SmoothedRemainderTriplet_Update), "auto_shared_math", "SmoothedRemainderTriplet_Update", GAME_MEMBER(SmoothedRemainderTriplet_Update)},
};
extern "C" const x32::Fn k3a_007862C0 = GAME_MEMBER(SmoothedRemainderTriplet_Update); extern "C" void k3_007862C0(x32::Cpu& c) { k3a_007862C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
