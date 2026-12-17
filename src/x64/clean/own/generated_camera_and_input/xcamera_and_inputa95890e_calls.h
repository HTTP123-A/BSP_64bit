// xcamera_and_inputa95890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa95890e_types.h"

namespace game::xcamera_and_inputa95890e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D5B638;   // table of functions
constexpr u32 kTable_GamepadForce = game::exe::var::rdata::rdata_D5B670;   // table of functions
constexpr u32 kTable_InputDeviceManager = game::exe::var::rdata::rdata_D5B72C;   // table of functions
constexpr u32 kTable_KeyboardInputDevice = game::exe::var::rdata::rdata_D5B6C4;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_GameController = game::exe::var::text::GameController;   // "GameController"
constexpr u32 kText_XBOX = game::exe::var::text::XBOX;   // "XBOX"
constexpr u32 kText_XBox = game::exe::var::text::XBox;   // "XBox"
constexpr u32 kText_Xbox = game::exe::var::text::Xbox;   // "Xbox"
constexpr u32 kText__360 = game::exe::var::rdata::rdata_D5B740;   // "360"
inline s32& g_E12F30 = global<s32>(game::exe::var::data::data_E12F30);
inline Ref<Object_9>& g_F8BBF4 = global<Ref<Object_9>>(game::exe::var::inputDevices);
namespace exe {
inline s32 InputDeviceTable_AttachDevice(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A904E0, game::exe::fn::camera::BSP_InputDeviceTable_AttachDevice, self, {a1, a2}); }
inline s32 NativeInputBackendGroups_Destroy(Word self) { return callVia<s32>(k3_00A90E00, game::exe::fn::camera::BSP_NativeInputBackendGroups_Destroy, self); }
inline s32 function_A94230(Word self) { return callVia<s32>(k3_00A94230, game::exe::fn::other::fn_A94230, self); }
inline s32 function_A94730(Word self, Word a1) { return callVia<s32>(k3_00A94730, game::exe::fn::other::fn_A94730, self, {a1}); }
inline Object_13* function_A948C0() { return callVia<Object_13*>(k3_00A948C0, game::exe::fn::other::fn_A948C0, 0); }
inline s32 GamepadForce_RefreshChannel(Word self, Word a1) { return callVia<s32>(k3_00A949A0, game::exe::fn::camera::BSP_GamepadForce_RefreshChannel, self, {a1}); }
inline s32 function_A95330(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A95330, game::exe::fn::other::fn_A95330, self, {a1, a2, a3, a4, a5}); }
inline s32 GamepadForce_PumpRequests(Word self, Word a1) { return callVia<s32>(k3_00A954C0, game::exe::fn::camera::BSP_GamepadForce_PumpRequests, self, {a1}); }
inline s32 function_A95680(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A95680, game::exe::fn::input::insertShake, self, {a1, a2}); }
inline s32 GamepadForce_ClearRequests(Word self) { return callVia<s32>(k3_00A95890, game::exe::fn::camera::BSP_GamepadForce_ClearRequests, self); }
inline s32 InputInstanceGuid_Equals(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A972E0, game::exe::fn::camera::BSP_InputInstanceGuid_Equals, self, edx_); }
inline s32 InputGuidVector_Append_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A97FA0, game::exe::fn::camera::BSP_InputGuidVector_Append_Provisional, self, {a1}); }
inline s32 InputDeviceManager_OnDeviceEnumerated(Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::camera::BSP_InputDeviceManager_OnDeviceEnumerated, {{&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 JoystickInputDevice_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A99940, game::exe::fn::camera::BSP_JoystickInputDevice_Construct, self, {a1, a2}); }
inline s32 MouseInputDevice_Construct(Word self, Word a1) { return callVia<s32>(k3_00A9A290, game::exe::fn::camera::BSP_MouseInputDevice_Construct, self, {a1}); }
inline s32 KeyboardInputDevice_Construct(Word self, Word a1) { return callVia<s32>(k3_00A9A3E0, game::exe::fn::camera::BSP_KeyboardInputDevice_Construct, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
