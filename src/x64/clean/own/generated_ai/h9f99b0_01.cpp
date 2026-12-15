// by hand: fix_network, 15.12.2026; the judge: proven
#include "h9f99b0_calls.h"

namespace game::h9f99b0 {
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
    {0x9F99B0, "auto_ai", "PilotBot_OpportunisticRocketRangeSlot", GAME_MEMBER(PilotBot_OpportunisticRocketRangeSlot)},
};
const bool installed = install(rows);
}  // namespace
}
