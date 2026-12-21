// by hand: fix_rest, 15.12.2026; the judge: proven
#include "own/ships/role_state.h"   // the cost of a unit lives in the owner of the role owner layer
#include "player_support_points_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_player_support_points {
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
        if (exe::Unit_LossCountingSlot(unit) == player && ::units::roleOf(unit).cost > 0.0f) points -= ::units::roleOf(unit).cost;
    }
    return points - exe::SpawnManager_SumRequestValue(g_F89B3C, player);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::supportPoints), "shared_player_support_points", "player_support_points", GAME_MEMBER(player_support_points)},
};
extern "C" const x32::Fn k3a_00946F00 = GAME_MEMBER(player_support_points); extern "C" void k3_00946F00(x32::Cpu& c) { k3a_00946F00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
