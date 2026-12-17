// xscript945450e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript945450e_types.h"

namespace game::xscript945450e {
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(game::exe::var::mission::unitStock);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_F89B54 = global<s32>(game::exe::var::data::data_F89B54);
inline u8& g_F89B58 = global<u8>(game::exe::var::data::data_F89B58);
inline s32& g_F89B5C = global<s32>(game::exe::var::data::data_F89B5C);
inline u8& g_F89B60 = global<u8>(game::exe::var::data::data_F89B60);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B64640, game::exe::fn::ship::moveRamps, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Matrix_BuildRotationZ(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B64780, game::exe::fn::matrix::buildRotationZ, self, edx_); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline Object_7* LuaObject_ResultCount(Word self) { return callVia<Object_7*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return callVia<s32>(k3_00B66450, game::exe::fn::planes::pushYesNo, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline Object_7* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_7*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline Object_7* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<Object_7*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline Object_7* NativeString_Assign(Word self, Word a1) { return callVia<Object_7*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 SceneDatabase_ResolveDeferredReferences(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sceneDatabase::resolveDeferredReferences, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_7* Game_SpawnEntityByName(Word self, Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_004C6BA0, game::exe::fn::game::spawnEntityByName, self, {a1, a2, a3}); }
inline Object_7* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Object_7*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
}
}
