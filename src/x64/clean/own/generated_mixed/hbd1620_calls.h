#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbd1620_types.h"

namespace game::hbd1620 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline s32& g_1090AA4 = global<s32>(0x1090AA4);
namespace exe {
inline s32 GameAllocator_PushFreeBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD13A0, 0xBD13A0, self, {a1, a2}); }
}
}
