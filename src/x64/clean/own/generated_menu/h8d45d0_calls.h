#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8d45d0_types.h"

namespace game::h8d45d0 {
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 XUserReadProfileSettings(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0xA4D4A0, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_3* operator_new(Word a1) { return call<Object_3*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
