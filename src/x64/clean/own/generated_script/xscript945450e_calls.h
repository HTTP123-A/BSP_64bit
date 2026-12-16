// xscript945450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript945450e_types.h"

namespace game::xscript945450e {
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(0xE18680);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F89B54 = global<s32>(0xF89B54);
inline u8& g_F89B58 = global<u8>(0xF89B58);
inline s32& g_F89B5C = global<s32>(0xF89B5C);
inline u8& g_F89B60 = global<u8>(0xF89B60);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<s32>(0xB64640, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 Matrix_BuildRotationZ(Word self, Word edx_) { return callRegisters<s32>(0xB64780, self, edx_); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline Object_7* LuaObject_ResultCount(Word self) { return call<Object_7*>(0xB66400, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return call<s32>(0xB66450, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline Object_7* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_7*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline Object_7* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<Object_7*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline Object_7* NativeString_Assign(Word self, Word a1) { return callVia<Object_7*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 SceneDatabase_ResolveDeferredReferences(Word self, Word ebx_) { return callWith<s32>(0x46AAB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_7* Game_SpawnEntityByName(Word self, Word a1, Word a2, Word a3) { return call<Object_7*>(0x4C6BA0, self, {a1, a2, a3}); }
inline Object_7* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Object_7*>(k3_00888760, 0x888760, self, edx_); }
}
}
