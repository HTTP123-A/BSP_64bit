#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_approach_circle_steer_types.h"

namespace game::ai_bot_approach_circle_steer {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 Circle2D_TangentPointsFrom(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F4840, game::exe::fn::other::BSP_Circle2D_TangentPointsFrom, self, edx_, {a1, a2, a3}); }
}
}
