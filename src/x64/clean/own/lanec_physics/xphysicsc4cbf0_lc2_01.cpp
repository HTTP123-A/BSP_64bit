// xphysicsc4cbf0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4cbf0_lc2_calls.h"

namespace game::xphysicsc4cbf0_lc2 {
namespace {
// C4CBF0
void DynSap_ProcessPendingEndpoints(DynSap* dynSap) {
    u32 value = 0u;
    while (value < dynSap->field_198) {
        auto* dynSap2 = dynSap->field_194.get()[s32(value)].get();
        exe::DynSap_AppendAxisEndpoints(dynSap, dynSap2, 0);
        exe::DynSap_AppendAxisEndpoints(dynSap, dynSap2, 1);
        exe::DynSap_AppendAxisEndpoints(dynSap, dynSap2, 2);
        exe::DynSap_UpdateKeysMoveLeft(dynSap2, dynSap, 0);
        exe::DynSap_UpdateKeysMoveLeft(dynSap2, dynSap, 1);
        exe::DynSap_UpdateAxisEndpoints(2, dynSap, dynSap2);
        ++value;
        dynSap2->field_2C = 1;
    }
    dynSap->field_198 = 0u;
}

// ---- functions whose arguments come in registers
void enter_C4CBF0(Cpu& c) { enterPrivate(c, 0, [&] { return DynSap_ProcessPendingEndpoints(incoming<DynSap*>(c.edi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynSap_ProcessPendingEndpoints_00C4CBF0), "lanec_physics", "DynSap_ProcessPendingEndpoints", enter_C4CBF0},
};
const bool installed = install(rows);
}  // namespace
}
