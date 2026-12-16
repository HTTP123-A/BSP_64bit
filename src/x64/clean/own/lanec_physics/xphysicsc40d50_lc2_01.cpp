// xphysicsc40d50_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc40d50_lc2_calls.h"

namespace game::xphysicsc40d50_lc2 {
namespace {
// C40D50
void Dyn_SAPRadixBroadPhaseManager_vslot1(SAPRadixBroadPhaseManager_Dyn* self, s32 arg1) {
    exe::DynRadix_RemoveSlot(arg1, self);
    exe::free(arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Dyn_SAPRadixBroadPhaseManager_vslot1), "lanec_physics", "Dyn_SAPRadixBroadPhaseManager_vslot1", GAME_MEMBER(Dyn_SAPRadixBroadPhaseManager_vslot1)},
};
const bool installed = install(rows);
}  // namespace
}
