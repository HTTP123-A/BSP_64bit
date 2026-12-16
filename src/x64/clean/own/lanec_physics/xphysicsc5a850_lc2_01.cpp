// xphysicsc5a850_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc5a850_lc2_calls.h"

namespace game::xphysicsc5a850_lc2 {
namespace {
// C5A850
void Dyn_SAPBroadPhaseManager_vslot3(SAPBroadPhaseManager_Dyn* self, s32 arg1) {
    if (self->field_198 > 10u) {
        exe::DynSap_RebuildRadixPairs(arg1);
        return;
    }
    exe::DynSap_ProcessPendingEndpoints(self);
    auto* child_AC = self->field_AC.get();
    auto* object = &self->field_B0;
    while (child_AC != object) {
        exe::DynSap_UpdateAxisEndpoints(0, self, child_AC);
        exe::DynSap_UpdateAxisEndpoints(1, self, child_AC);
        exe::DynSap_UpdateAxisEndpoints(2, self, child_AC);
        child_AC = child_AC->field_40.get();
    }
}

// ---- functions whose arguments come in registers
void enter_C5A850(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_SAPBroadPhaseManager_vslot3(incoming<SAPBroadPhaseManager_Dyn*>(c.ecx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Dyn_SAPBroadPhaseManager_vslot3), "lanec_physics", "Dyn_SAPBroadPhaseManager_vslot3", enter_C5A850},
};
const bool installed = install(rows);
}  // namespace
}
