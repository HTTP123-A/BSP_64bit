// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h946f00_calls.h"

namespace game::h946f00 {
namespace {
// 946F00
// to polish: 2 places without a name
float player_support_points(s32 player) {
    float points = exe::team_support_points_cap(player);
    for (auto* node = g_E188A8->field_19CC->field_58.get(); node; node = node->field_4.get()) {
        Unit* unit = node->unit_8.get();
        if (unit->inWorld == 0 || unit->gone != 0 || unit->dying != 0 || unit->removed != 0) continue;
        if (callVirtual<bool>(unit, 23, {15})) {                          // a plane: its leader stands for the squadron
            if (!exe::Unit_IsSquadronFlightLeader(unit)) continue;
            unit = unit->squadron.get();
        }
        if (exe::Unit_LossCountingSlot(unit) == player && unit->cost > 0.0f) points -= unit->cost;
    }
    return points - exe::SpawnManager_SumRequestValue(g_F89B3C, player);
}

x32::Rep rows[] = {
    {0x946F00, "auto_mixed", "player_support_points", GAME_MEMBER(player_support_points)},
};
const bool installed = install(rows);
}  // namespace
}
