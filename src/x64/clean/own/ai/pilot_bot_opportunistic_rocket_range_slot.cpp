// by hand: fix_network, 15.12.2026; the judge: proven
#include "pilot_bot_opportunistic_rocket_range_slot_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_pilot_bot_opportunistic_rocket_range_slot {
namespace {
// 9F99B0
s32 PilotBot_OpportunisticRocketRangeSlot(PilotBot* self) {
    if (self) {
        if (callVirtual<bool>(self, 23, {15})) return (exe::Unit_UsesSmallTurnRollLimit(self) ? -1 : 0) + 1;
        if (callVirtual<bool>(self, 23, {6})) {
            if (callVirtual<bool>(self, 23, {9}) || callVirtual<bool>(self, 23, {13})) return 2;
            if (!callVirtual<bool>(self, 23, {11}) && !callVirtual<bool>(self, 23, {10})) return 4;
            return 3;
        }
    }
    return 5;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_PilotBot_OpportunisticRocketRangeSlot), "ai_pilot_bot_opportunistic_rocket_range_slot", "PilotBot_OpportunisticRocketRangeSlot", GAME_MEMBER(PilotBot_OpportunisticRocketRangeSlot)},
};
extern "C" const x32::Fn k3a_009F99B0 = GAME_MEMBER(PilotBot_OpportunisticRocketRangeSlot); extern "C" void k3_009F99B0(x32::Cpu& c) { k3a_009F99B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
