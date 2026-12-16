// xcamera_and_inputa983c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa983c0e_types.h"

namespace game::xcamera_and_inputa983c0e {
constexpr u32 kFunction_InputDeviceManager_EnumDevicesCallbackA = 0xA982B0;
constexpr u32 kFunction_JoystickObject_DestroyName_Provisional = 0xA99160;
constexpr u32 kTable_JoystickInputDevice = 0xD5B7F0;   // table of functions
inline Ref<Object_17>& g_1090AB0 = global<Ref<Object_17>>(0x1090AB0);
namespace exe {
inline s32 GamepadForce_DestroyState(Word self) { return call<s32>(0xA95A80, self); }
inline bool JoystickInputDevice_BindingDown(Word self, Word a1) { return call<bool>(0xA98780, self, {a1}); }
inline float JoystickInputDevice_BindingValue(Word self, Word a1) { return callFloatVia(k3_00A98940, 0xA98940, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
