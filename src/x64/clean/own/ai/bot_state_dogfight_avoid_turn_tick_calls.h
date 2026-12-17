#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_state_dogfight_avoid_turn_tick_types.h"

namespace game::ai_bot_state_dogfight_avoid_turn_tick {

namespace exe {
inline s32 BotStateDogfightAvoid_CommonTick(Word self, Word a1) { return callVia<s32>(k3_009A7A50, game::exe::fn::ai::BSP_BotStateDogfightAvoid_CommonTick, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
}
}
