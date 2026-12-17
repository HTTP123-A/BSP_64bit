#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "input_device_manager_construct_types.h"

namespace game::camera_input_input_device_manager_construct {
namespace exe {
inline void InputDeviceTable_AttachDevice(Word self, Word a1, Word a2) { callVia<u32>(k3_00A904E0, game::exe::fn::camera::BSP_InputDeviceTable_AttachDevice, self, {a1, a2}); }
inline void NativeInputBackendGroups_Construct(Word self) { callVia<u32>(k3_00A91570, game::exe::fn::camera::BSP_NativeInputBackendGroups_Construct, self); }
inline s32 XInputDevice_Construct(Word self, Word a1) { return callVia<s32>(k3_00A9A5A0, game::exe::fn::camera::BSP_XInputDevice_Construct, self, {a1}); }
inline void DirectInput8Create(Word instance, Word version, Word interface, Word result, Word outer) { call(game::exe::fn::other::fn_C2E016, 0, {instance, version, interface, result, outer}); }
}
}
