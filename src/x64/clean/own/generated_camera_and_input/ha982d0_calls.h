#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha982d0_types.h"

namespace game::ha982d0 {
constexpr u32 kFunction_InputDeviceManager_EnumDevicesCallbackA = game::exe::fn::camera::BSP_InputDeviceManager_EnumDevicesCallbackA;
constexpr u32 kImport_GetModuleHandleA = game::exe::var::import::kernel32_GetModuleHandleA;   // import
constexpr u32 kTable_InputDeviceManager = game::exe::var::rdata::rdata_D5B72C;   // table of functions
namespace exe {
inline void InputDeviceTable_AttachDevice(Word self, Word a1, Word a2) { callVia<u32>(k3_00A904E0, game::exe::fn::camera::BSP_InputDeviceTable_AttachDevice, self, {a1, a2}); }
inline void NativeInputBackendGroups_Construct(Word self) { callVia<u32>(k3_00A91570, game::exe::fn::camera::BSP_NativeInputBackendGroups_Construct, self); }
inline s32 XInputDevice_Construct(Word self, Word a1) { return callVia<s32>(k3_00A9A5A0, game::exe::fn::camera::BSP_XInputDevice_Construct, self, {a1}); }
inline void DirectInput8Create(Word instance, Word version, Word interface, Word result, Word outer) { call(game::exe::fn::other::fn_C2E016, 0, {instance, version, interface, result, outer}); }
}
}
