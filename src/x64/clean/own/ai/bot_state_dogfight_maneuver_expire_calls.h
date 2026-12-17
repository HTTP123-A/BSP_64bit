#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_state_dogfight_maneuver_expire_types.h"

namespace game::ai_bot_state_dogfight_maneuver_expire {
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
namespace exe {
inline s32 BotStateDogfightManeuver_ArmFromAim(Word self) { return callVia<s32>(k3_009A8560, game::exe::fn::other::BSP_BotStateDogfightManeuver_ArmFromAim, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, game::exe::fn::planes::canDrop, self, {a1}); }
inline bool Unit_PilotTargetIs(Word self, Word a1) { return callVia<bool>(k3_007BBC10, game::exe::fn::planes::BSP_Unit_PilotTargetIs, self, {a1}); }
}
}
