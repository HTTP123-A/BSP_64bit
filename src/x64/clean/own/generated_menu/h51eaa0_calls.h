#pragma once
#include "h51eaa0_types.h"

namespace game::h51eaa0 {
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(game::exe::var::view);
inline float& g_1252000 = global<float>(game::exe::var::ultra::ultra_1252000);
inline double& g_1252008 = global<double>(game::exe::var::ultra::ultra_1252008);
namespace exe {
inline bool InputAction_HasDeviceQuery1C(Word self) { return call<bool>(game::exe::fn::camera::BSP_InputAction_HasDeviceQuery1C, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline Object_2* InputManager_GetSingleton(Word self) { return call<Object_2*>(game::exe::fn::input::get, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(game::exe::fn::input::actionPressed, 0, {a1}); }
}
}
