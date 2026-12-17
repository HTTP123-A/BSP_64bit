// xcamera_and_input6971c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input6971c0e_types.h"

namespace game::xcamera_and_input6971c0e {
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(game::exe::var::inputDevices);
namespace exe {
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline Object_15* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_004BA6D0, game::exe::fn::menu::device, self, {a1, a2}); }
inline s32 NativeInputModifierVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00696DE0, game::exe::fn::camera::BSP_NativeInputModifierVector_Reserve, self, {a1}); }
inline s32 InputConfiguration_Clear(Word self) { return callVia<s32>(k3_00698730, game::exe::fn::camera::BSP_InputConfiguration_Clear, self); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::inputConfiguration::load, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0069B790, game::exe::fn::other::STL_Copy20_0069b790, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0069B810, game::exe::fn::other::STL_CopyBackward20_0069b810, 0, {a1, a2, a3}); }
inline s32 function_69D580(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0069D580, game::exe::fn::camera_and_input::fn_69D580, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0069D610, game::exe::fn::app::STL_UninitFillN20_0069d610, self, edx_, {a1, a2, a3, a4}); }
}
}
