#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_binoculars_step_input_axes_types.h"

namespace game::menu_hud_binoculars_step_input_axes {
inline Ref<Object_4>& g_E198C4 = owners::view<Ref<Object_4>>();
inline float& g_1252000 = global<float>(game::exe::var::ultra::ultra_1252000);
inline double& g_1252008 = global<double>(game::exe::var::ultra::ultra_1252008);
namespace exe {
inline bool InputAction_HasDeviceQuery1C(Word self) { return callVia<bool>(k3_00A92090, game::exe::fn::camera::BSP_InputAction_HasDeviceQuery1C, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline Object_2* InputManager_GetSingleton(Word self) { return callVia<Object_2*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
}
}
