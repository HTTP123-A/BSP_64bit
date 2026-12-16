#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h977820_types.h"

namespace game::h977820 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline Ref<Object_6>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<Ref<Object_6>*>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline Object_2* function_975D00(Word self, Word a1) { return callVia<Object_2*>(k3_00975D00, 0x975D00, self, {a1}); }
}
}
