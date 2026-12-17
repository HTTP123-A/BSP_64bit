// xcamera_and_inputa983c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa983c0e_types.h"

namespace game::xcamera_and_inputa983c0e {
constexpr u32 kFunction_InputDeviceManager_EnumDevicesCallbackA = game::exe::fn::camera::BSP_InputDeviceManager_EnumDevicesCallbackA;
constexpr u32 kFunction_JoystickObject_DestroyName_Provisional = game::exe::fn::camera::BSP_JoystickObject_DestroyName_Provisional;
constexpr u32 kTable_JoystickInputDevice = game::exe::var::rdata::rdata_D5B7F0;   // table of functions
inline Ref<Object_17>& g_1090AB0 = global<Ref<Object_17>>(game::exe::var::timer);
namespace exe {
inline s32 GamepadForce_DestroyState(Word self) { return callVia<s32>(k3_00A95A80, game::exe::fn::camera::BSP_GamepadForce_DestroyState, self); }
inline bool JoystickInputDevice_BindingDown(Word self, Word a1) { return callVia<bool>(k3_00A98780, game::exe::fn::camera::BSP_JoystickInputDevice_BindingDown, self, {a1}); }
inline float JoystickInputDevice_BindingValue(Word self, Word a1) { return callFloatVia(k3_00A98940, game::exe::fn::camera::BSP_JoystickInputDevice_BindingValue, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
