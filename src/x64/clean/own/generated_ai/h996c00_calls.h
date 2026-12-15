#pragma once
#include "h996c00_types.h"

namespace game::h996c00 {
constexpr u32 kText_decorated = 0xD1EA1C;   // "decorated"
constexpr u32 kText_timeLeft = 0xCE7318;   // "timeLeft"
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 BotCondition_CreateFromArchive(Word self) { return call<s32>(0x9968D0, self); }
}
}
