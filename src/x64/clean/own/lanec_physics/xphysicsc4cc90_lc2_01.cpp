// xphysicsc4cc90_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4cc90_lc2_calls.h"

namespace game::xphysicsc4cc90_lc2 {
namespace {
// C4CC90
Object_2* Dyn_SAPBroadPhaseManager_vslot1(SAPBroadPhaseManager_Dyn* self, Object_2* object) {
    if (object->field_2C == 0) {
        auto* object2 = advance(self->field_194.get(), self->field_198 * 4);
        auto* child_194 = self->field_194.get();
        if (child_194 != object2) {
            while (child_194->field_0.get() != object) {
                child_194 = advance(child_194, 4);
                if (child_194 == object2) break;
            }
        }
        auto* object3 = advance(self->field_194.get(), self->field_198 * 4 + -4);
        if (child_194 != object3) {
            Object_3* object4{};
            do {
                child_194->field_0.address = child_194->field_4.address;
                child_194 = advance(child_194, 4);
                object4 = advance(self->field_194.get(), self->field_198 * 4 + -4);
            } while (child_194 != object4);
        }
        --self->field_198;
    }
    else {
        exe::DynSap_RemoveEndpoints(self, 0, object);
        exe::DynSap_RemoveEndpoints(self, 1, object);
        exe::DynSap_RemoveEndpoints(self, 2, object);
        exe::DynSap_RetireEndpointPairs(self, object);
    }
    const s32 value_30 = object->field_30;
    if (object->field_1C == 0) {
        if (value_30 != 0) exe::free(value_30);
        object->field_40->field_3C.address = object->field_3C.address;
        object->field_3C->field_40.address = object->field_40.address;
        auto* child_68 = self->field_68.get();
        object->field_40.address = addressOf(child_68);
        --self->field_F4;
        self->field_68.address = addressOf(object);
        return child_68;
    }
    if (value_30 != 0) exe::free(value_30);
    object->field_40->field_3C.address = object->field_3C.address;
    auto* child_40 = object->field_40.get();
    object->field_3C->field_40.address = addressOf(child_40);
    object->field_40.address = self->field_104.address;
    --self->field_190;
    self->field_104.address = addressOf(object);
    return child_40;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Dyn_SAPBroadPhaseManager_vslot1), "lanec_physics", "Dyn_SAPBroadPhaseManager_vslot1", GAME_MEMBER(Dyn_SAPBroadPhaseManager_vslot1)},
};
const bool installed = install(rows);
}  // namespace
}
