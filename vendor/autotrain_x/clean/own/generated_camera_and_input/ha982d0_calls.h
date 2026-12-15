#pragma once
#include "ha982d0_types.h"

namespace game::ha982d0 {
constexpr u32 kFunction_InputDeviceManager_EnumDevicesCallbackA = 0xA982B0;
constexpr u32 kImport_GetModuleHandleA = 0xCE215C;   // import
constexpr u32 kTable_InputDeviceManager = 0xD5B72C;   // table of functions
namespace exe {
inline void InputDeviceTable_AttachDevice(Word self, Word a1, Word a2) { call(0xA904E0, self, {a1, a2}); }
inline void NativeInputBackendGroups_Construct(Word self) { call(0xA91570, self); }
inline s32 XInputDevice_Construct(Word self, Word a1) { return call<s32>(0xA9A5A0, self, {a1}); }
inline void DirectInput8Create(Word instance, Word version, Word interface, Word result, Word outer) { call(0xC2E016, 0, {instance, version, interface, result, outer}); }
}
}
