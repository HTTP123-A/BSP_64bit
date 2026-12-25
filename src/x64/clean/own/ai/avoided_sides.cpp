// avoided_sides.cpp - whose ships the computer's captain keeps clear of: a rule of his own, of the ship's orders and of the game's settings.
#include "avoid_settings.h"
#include "neighbour.h"
#include "ship_navigation.h"
#include "own/weapons/director/state/settings.h"

namespace game::ai {
bool sideCounts(const void* at, s32 side) {
    const auto* navigation = static_cast<const Navigation*>(at);
    if (navigation->avoids < 0) return false;                                // kAvoidNobody
    const auto* director = callVia<const void*>(k3_0080E160, ::game::exe::fn::unitInstance::weaponDirectorDirect, navigation->ship);
    if (!::weapons::director::shipSettingsOf(director).avoidsShips || !avoidanceRules().avoidFriends) return false;
    return side == kAvoidAll || navigation->avoids == kAvoidAll || side == navigation->avoids;
}

namespace {
extern "C" const x32::Fn k3a_009EC770 = GAME_MEMBER(sideCounts); extern "C" void k3_009EC770(x32::Cpu& c) { k3a_009EC770(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleSideAccepted), "ai_ships", "sideCounts", k3a_009EC770},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
