// xshipsc32d20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc32d20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshipsc32d20e {
namespace {
// C32D20
s32 DYN_ConvexHull_VertexCount(DYN* self) {
    return self->field_0->field_4;
}

// C357B0
void function_C357B0(Object_3* self, Object_4* object) {
    self->field_58 = object->field_0;
    self->field_5C = object->field_4;
    self->field_60 = object->field_8;
    callVirtual(self, 0);
}

// C357D0
s32 function_C357D0(s32 value) {
    return value + 88;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::DYN_ConvexHull_VertexCount_00C32D20), "auto_ships", "DYN_ConvexHull_VertexCount", GAME_MEMBER(DYN_ConvexHull_VertexCount)},
    {EXE_ROW(fn::joint::setAnchor), "auto_ships", "function_C357B0", GAME_MEMBER(function_C357B0)},
    {EXE_ROW(fn::joint::anchor), "auto_ships", "function_C357D0", GAME_MEMBER(function_C357D0)},
};
extern "C" const x32::Fn k3a_00C32D20 = GAME_MEMBER(DYN_ConvexHull_VertexCount); extern "C" void k3_00C32D20(x32::Cpu& c) { k3a_00C32D20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
