// by hand: fix_scene, 15.12.2026; the judge: proven
#include "dyn_lcp_solver_store_contact_impulses_calls.h"

namespace game::physics_dyn_lcp_solver_store_contact_impulses {
namespace {
// C35020
// to polish: 2 places without a name
void Dyn_LCPSolver_StoreContactImpulses(Object_1* object) {
    auto* child_EA68 = object->field_EA68.get();
    s32 value_4 = child_EA68->field_4;
    if (value_4 > 0) {
        auto* child_0 = child_EA68->field_0.get();
        s32 value = 0;
        float* p{};
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_02->field_C8 > 0) {
                const s32 value_EA94 = object->field_EA94;
                float* p2 = pointer<float>(value_EA94 + value * 4);
                auto* object2 = &child_02->field_30;
                Object_6* object3 = pointer<Object_6>(object->field_EA8C - value_EA94);
                s32 value2 = 0;
                for (;;) {
                    ++value2;
                    at<float>(object2, -4) = at<float>(object3, s32(addressOf(p2)));
                    ++value;
                    p = p2 + 1;
                    object2->field_0 = *p2;
                    object2 = advance(object2, 48);
                    if (value2 >= child_02->field_C8) break;
                    p2 = p;
                }
            }
            child_0 = advance(child_0, 4);
            const s32 value3 = value_4 - 1;
            if (value_4 == 1) break;
            value_4 = value3;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Dyn_LCPSolver_StoreContactImpulses), "physics_dyn_lcp_solver_store_contact_impulses", "Dyn_LCPSolver_StoreContactImpulses", GAME_STDCALL(Dyn_LCPSolver_StoreContactImpulses)},
};
const bool installed = install(rows);
}  // namespace
}
