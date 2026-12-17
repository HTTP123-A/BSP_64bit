#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_approach_kamikaze_distance_to_aim_point_types.h"

namespace game::ai_bot_approach_kamikaze_distance_to_aim_point {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
}
}
