#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "land_convoy_disband_and_kill_members_types.h"

namespace game::scene_land_convoy_disband_and_kill_members {

namespace exe {
inline s32 MissionEntity_OnKilledPlayerUnit(Word self) { return callVia<s32>(k3_00779AF0, game::exe::fn::planes::onKilledUnit, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
