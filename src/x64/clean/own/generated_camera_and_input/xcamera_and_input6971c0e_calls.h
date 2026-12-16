// xcamera_and_input6971c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input6971c0e_types.h"

namespace game::xcamera_and_input6971c0e {
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
namespace exe {
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline Object_15* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return call<Object_15*>(0x4BA6D0, self, {a1, a2}); }
inline s32 NativeInputModifierVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00696DE0, 0x696DE0, self, {a1}); }
inline s32 InputConfiguration_Clear(Word self) { return call<s32>(0x698730, self); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(0x698A10, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return call<s32>(0x69B790, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return call<s32>(0x69B810, 0, {a1, a2, a3}); }
inline s32 function_69D580(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0069D580, 0x69D580, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x69D610, self, edx_, {a1, a2, a3, a4}); }
}
}
