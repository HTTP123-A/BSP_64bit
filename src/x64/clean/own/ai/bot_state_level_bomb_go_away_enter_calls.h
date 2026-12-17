#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_state_level_bomb_go_away_enter_types.h"

namespace game::ai_bot_state_level_bomb_go_away_enter {
inline u32& g_F876B0 = global<u32>(game::exe::var::stepNumber);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_2* GameTuning_GetSingleton(Word self) { return callVia<Object_2*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Unit_LargestAaGunRange(Word self) { return callFloatVia(k3_007B5BE0, game::exe::fn::weapons::BSP_Unit_LargestAaGunRange, self); }
}
}
