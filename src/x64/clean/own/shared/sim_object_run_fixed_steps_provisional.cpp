// by hand: fix_rest, 15.12.2026; the judge: proven
#include "sim_object_run_fixed_steps_provisional_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_sim_object_run_fixed_steps_provisional {
namespace {
// 8746A0
void SimObject_RunFixedSteps_Provisional(SimObject* self, s32 steps) {
    const float step = 0.05f;
    for (s32 left = steps; left != 0; --left) {
        callVirtual(self, 1, {step});
        callVirtual(self, 3);
        callVirtual(self, 2, {step});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shot::runSteps), "shared_sim_object_run_fixed_steps_provisional", "SimObject_RunFixedSteps_Provisional", GAME_MEMBER(SimObject_RunFixedSteps_Provisional)},
};
extern "C" const x32::Fn k3a_008746A0 = GAME_MEMBER(SimObject_RunFixedSteps_Provisional); extern "C" void k3_008746A0(x32::Cpu& c) { k3a_008746A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
