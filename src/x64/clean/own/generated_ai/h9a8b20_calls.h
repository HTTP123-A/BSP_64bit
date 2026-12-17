#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9a8b20_types.h"

namespace game::h9a8b20 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 BotStateDogfightManeuver_Expire(Word self) { return callVia<s32>(k3_009A86F0, game::exe::fn::other::BSP_BotStateDogfightManeuver_Expire, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline u8 Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<u8>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
