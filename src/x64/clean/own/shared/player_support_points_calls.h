#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "player_support_points_types.h"

namespace game::shared_player_support_points {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
inline Ref<SpawnManager>& g_F89B3C = global<Ref<SpawnManager>>(game::exe::var::units::spawnManager);
namespace exe {
inline s32 Unit_LossCountingSlot(Word self) { return callVia<s32>(k3_009FFD20, game::exe::fn::mission::lossSlot, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline float team_support_points_cap(Word self) { return callFloatVia(k3_00942130, game::exe::fn::units::highestPoints, self); }
inline float SpawnManager_SumRequestValue(Word self, Word a1) { return callFloatVia(k3_00946970, game::exe::fn::spawnManager::sumRequestValue, self, {a1}); }
}
}
