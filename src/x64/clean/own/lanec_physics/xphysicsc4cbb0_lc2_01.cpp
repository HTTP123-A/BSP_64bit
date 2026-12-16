// xphysicsc4cbb0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4cbb0_lc2_calls.h"

namespace game::xphysicsc4cbb0_lc2 {
namespace {
// C4CBB0
void Dyn_SAPBroadPhaseManager_vslot2(SAPBroadPhaseManager_Dyn* self, Object_2* object) {
    if (object->field_2C != 0) {
        exe::DynSap_UpdateAxisEndpoints(0, self, object);
        exe::DynSap_UpdateAxisEndpoints(1, self, object);
        exe::DynSap_UpdateAxisEndpoints(2, self, object);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Dyn_SAPBroadPhaseManager_vslot2), "lanec_physics", "Dyn_SAPBroadPhaseManager_vslot2", GAME_MEMBER(Dyn_SAPBroadPhaseManager_vslot2)},
};
const bool installed = install(rows);
}  // namespace
}
