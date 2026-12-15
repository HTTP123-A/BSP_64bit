#pragma once
#include "h660190_types.h"

namespace game::h660190 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
namespace exe {
inline bool AirOpsSlotRecord_IsOut(Word self) { return call<bool>(0x658530, self); }
inline s32 AirOpsSlotRecord_Assign(Word self, Word a1) { return call<s32>(0x65CA50, self, {a1}); }
}
}
