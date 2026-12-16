// xcamera_and_inputa99710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa99710e_types.h"

namespace game::xcamera_and_inputa99710e {
constexpr u32 kFunction_JoystickInputDevice_CountObjectsCallbackA = 0xA98B90;
constexpr u32 kFunction_JoystickInputDevice_ObjectCallbackA = 0xA99920;
constexpr u32 kFunction_JoystickObject_DestroyName_Provisional = 0xA99160;
constexpr u32 kFunction_JoystickObject_InitializeName_Provisional = 0xA99150;
constexpr u32 kTable_JoystickInputDevice = 0xD5B7F0;   // table of functions
constexpr u32 kText_Down = 0xD5B840;   // "/Down"
constexpr u32 kText_Left = 0xD5B830;   // "/Left"
constexpr u32 kText_Mouse = 0xD5B8A4;   // "Mouse"
constexpr u32 kText_Right = 0xD5B838;   // "/Right"
constexpr u32 kText_Up = 0xD5B848;   // "/Up"
constexpr u32 kText_XBOX = 0xD5B74C;   // "XBOX"
constexpr u32 kText_XBox = 0xD5B744;   // "XBox"
constexpr u32 kText_Xbox = 0xD5B754;   // "Xbox"
constexpr u32 kText__360 = 0xD5B740;   // "360"
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(0x109CF04);
namespace exe {
inline s32 GamepadInputDevice_Initialize_Provisional(Word self) { return callVia<s32>(k3_00A95D70, 0xA95D70, self); }
inline bool JoystickInputDevice_Poll(Word self, Word a1) { return call<bool>(0xA98E30, self, {a1}); }
inline s32 JoystickInputDevice_DescribeObject(Word self, Word a1) { return callVia<s32>(k3_00A992F0, 0xA992F0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Platform_GetWindow_Provisional(Word self) { return call<s32>(0xBEC230, self); }
inline Object_9* operator_new(Word a1) { return call<Object_9*>(0xBF55BE, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
}
}
