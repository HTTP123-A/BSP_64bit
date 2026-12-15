#pragma once
#include "h9fc260_types.h"

namespace game::h9fc260 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
namespace exe {
inline LegLock* BotPathLegLock_Get(Word self) { return call<LegLock*>(0x9FB010, self); }
inline float* operator_new(Word a1) { return call<float*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return call<GameTuning*>(0x42E740, self); }
}
}
