#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb192f0_types.h"

namespace game::hb192f0 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_Material = 0xD5E520;   // table of functions
inline s32& g_F8D408 = global<s32>(0xF8D408);
inline Ref<Ref<Object_7>>& g_F8D40C = global<Ref<Ref<Object_7>>>(0xF8D40C);
inline u32& g_F8D418 = global<u32>(0xF8D418);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
}
}
