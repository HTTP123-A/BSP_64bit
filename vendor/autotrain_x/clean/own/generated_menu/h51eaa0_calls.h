#pragma once
#include "h51eaa0_types.h"

namespace game::h51eaa0 {
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(0xE198C4);
inline float& g_1252000 = global<float>(0x1252000);
inline double& g_1252008 = global<double>(0x1252008);
namespace exe {
inline bool InputAction_HasDeviceQuery1C(Word self) { return call<bool>(0xA92090, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(0x42AC60, self, {a1, a2}); }
inline Object_2* InputManager_GetSingleton(Word self) { return call<Object_2*>(0x4BEC00, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
}
}
