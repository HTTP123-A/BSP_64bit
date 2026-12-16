#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h660190_types.h"

namespace game::h660190 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
namespace exe {
inline bool AirOpsSlotRecord_IsOut(Word self) { return callVia<bool>(k3_00658530, game::exe::fn::other::BSP_AirOpsSlotRecord_IsOut, self); }
inline s32 AirOpsSlotRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0065CA50, game::exe::fn::other::BSP_AirOpsSlotRecord_Assign, self, {a1}); }
}
}
