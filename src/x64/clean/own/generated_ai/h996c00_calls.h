#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h996c00_types.h"

namespace game::h996c00 {
constexpr u32 kText_decorated = game::exe::var::text::decorated;   // "decorated"
constexpr u32 kText_timeLeft = game::exe::var::text::timeLeft;   // "timeLeft"
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 BotCondition_CreateFromArchive(Word self) { return callVia<s32>(k3_009968D0, game::exe::fn::files::BSP_BotCondition_CreateFromArchive, self); }
}
}
