// xphysicsc32000_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc32000_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc32000_lc2 {
namespace {
// C32000
void* Object_FieldAt8Accessor(Object* self) {
    return &self->field_8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::object::fieldAt8Accessor), "lanec_shared", "Object_FieldAt8Accessor", GAME_MEMBER(Object_FieldAt8Accessor)},
};
extern "C" const x32::Fn k3a_00C32000 = GAME_MEMBER(Object_FieldAt8Accessor); extern "C" void k3_00C32000(x32::Cpu& c) { k3a_00C32000(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
