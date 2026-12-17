#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9fc260_types.h"

namespace game::h9fc260 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
namespace exe {
inline LegLock* BotPathLegLock_Get(Word self) { return callVia<LegLock*>(k3_009FB010, game::exe::fn::other::BSP_BotPathLegLock_Get, self); }
inline float* operator_new(Word a1) { return call<float*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
}
}
