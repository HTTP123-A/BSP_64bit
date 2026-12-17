// xcamera_and_inputa99710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa99710e_types.h"

namespace game::xcamera_and_inputa99710e {
constexpr u32 kFunction_JoystickInputDevice_CountObjectsCallbackA = game::exe::fn::camera::BSP_JoystickInputDevice_CountObjectsCallbackA;
constexpr u32 kFunction_JoystickInputDevice_ObjectCallbackA = game::exe::fn::camera::BSP_JoystickInputDevice_ObjectCallbackA;
constexpr u32 kFunction_JoystickObject_DestroyName_Provisional = game::exe::fn::camera::BSP_JoystickObject_DestroyName_Provisional;
constexpr u32 kFunction_JoystickObject_InitializeName_Provisional = game::exe::fn::camera::BSP_JoystickObject_InitializeName_Provisional;
constexpr u32 kTable_JoystickInputDevice = game::exe::var::rdata::rdata_D5B7F0;   // table of functions
constexpr u32 kText_Down = game::exe::var::text::Down_D5B840;   // "/Down"
constexpr u32 kText_Left = game::exe::var::text::Left_D5B830;   // "/Left"
constexpr u32 kText_Mouse = game::exe::var::text::Mouse;   // "Mouse"
constexpr u32 kText_Right = game::exe::var::text::Right_D5B838;   // "/Right"
constexpr u32 kText_Up = game::exe::var::text::Up_D5B848;   // "/Up"
constexpr u32 kText_XBOX = game::exe::var::text::XBOX;   // "XBOX"
constexpr u32 kText_XBox = game::exe::var::text::XBox;   // "XBox"
constexpr u32 kText_Xbox = game::exe::var::text::Xbox;   // "Xbox"
constexpr u32 kText__360 = game::exe::var::rdata::rdata_D5B740;   // "360"
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(game::exe::var::application);
namespace exe {
inline s32 GamepadInputDevice_Initialize_Provisional(Word self) { return callVia<s32>(k3_00A95D70, game::exe::fn::camera::BSP_GamepadInputDevice_Initialize_Provisional, self); }
inline bool JoystickInputDevice_Poll(Word self, Word a1) { return callVia<bool>(k3_00A98E30, game::exe::fn::camera::BSP_JoystickInputDevice_Poll, self, {a1}); }
inline s32 JoystickInputDevice_DescribeObject(Word self, Word a1) { return callVia<s32>(k3_00A992F0, game::exe::fn::camera::BSP_JoystickInputDevice_DescribeObject, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Platform_GetWindow_Provisional(Word self) { return callVia<s32>(k3_00BEC230, game::exe::fn::application::window, self); }
inline Object_9* operator_new(Word a1) { return call<Object_9*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
}
}
