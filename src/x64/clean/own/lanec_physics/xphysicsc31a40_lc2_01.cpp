// xphysicsc31a40_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc31a40_lc2_calls.h"

namespace game::xphysicsc31a40_lc2 {
namespace {
// C31A40
void Dyn_World_SetCallbackOwner(Dyn* self, s32 arg1) {
    self->field_24 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Dyn_World_SetCallbackOwner), "lanec_physics", "Dyn_World_SetCallbackOwner", GAME_MEMBER(Dyn_World_SetCallbackOwner)},
};
const bool installed = install(rows);
}  // namespace
}
