#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4bc580_types.h"

namespace game::h4bc580 {
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 XUserReadStats(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xA4D404, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
