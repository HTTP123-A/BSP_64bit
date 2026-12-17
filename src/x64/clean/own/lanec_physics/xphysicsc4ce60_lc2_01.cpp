// xphysicsc4ce60_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4ce60_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc4ce60_lc2 {
namespace {
// C4CE60
Object_2* DynSap_InitializeEndpoint(DynSap* self, s32 extra, Object_2* object, Object_3* object2) {
    object->dynSap_0.address = addressOf(self);
    object->field_1C = u8(extra);
    object->field_4 = object2->field_0;
    object->field_8 = object2->field_4;
    object->field_C = object2->field_8;
    object->field_10 = object2->field_C;
    object->field_14 = object2->field_10;
    object->field_18 = object2->field_14;
    object->field_30.address = 0;
    object->field_34 = 0u;
    object->field_38 = 0;
    object->field_38 = 10;
    auto* new_ = exe::operator_new(40);
    auto* p = new_;
    for (u32 i = 0u; i < object->field_34; ++i) {
        if (p) p[i] = object->field_30.get()[i];
    }
    auto* child_30 = object->field_30.get();
    if (child_30) exe::free(child_30);
    object->field_30.address = addressOf(new_);
    object->field_2C = 0;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_DynSap_InitializeEndpoint_00C4CE60), "lanec_physics", "DynSap_InitializeEndpoint", GAME_REGISTERS(DynSap_InitializeEndpoint)},
};
extern "C" const x32::Fn k3a_00C4CE60 = GAME_REGISTERS(DynSap_InitializeEndpoint); extern "C" void k3_00C4CE60(x32::Cpu& c) { k3a_00C4CE60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
