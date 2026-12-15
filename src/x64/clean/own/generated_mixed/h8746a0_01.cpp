// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h8746a0_calls.h"

namespace game::h8746a0 {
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
    {0x8746A0, "auto_mixed", "SimObject_RunFixedSteps_Provisional", GAME_MEMBER(SimObject_RunFixedSteps_Provisional)},
};
const bool installed = install(rows);
}  // namespace
}
