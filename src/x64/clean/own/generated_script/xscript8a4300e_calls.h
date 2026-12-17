// xscript8a4300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8a4300e_types.h"

namespace game::xscript8a4300e {
constexpr u32 kText_luaMW_GetPosition_failed = game::exe::var::text::luaMW_GetPosition_failed;   // "luaMW_GetPosition failed:"
constexpr u32 kText_luaMW_PilotRetreat_failed = game::exe::var::text::luaMW_PilotRetreat_failed;   // "luaMW_PilotRetreat failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<World>& g_E188A8 = global<Ref<World>>(game::exe::var::theGame);
inline s32& g_F87F98 = global<s32>(game::exe::var::data::data_F87F98);
inline u8& g_F87F9C = global<u8>(game::exe::var::data::data_F87F9C);
inline s32& g_F88090 = global<s32>(game::exe::var::data::data_F88090);
inline u8& g_F88094 = global<u8>(game::exe::var::data::data_F88094);
namespace exe {
inline EntityPose* LuaObject_ResultCount(Word self) { return callVia<EntityPose*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline EntityPose* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityPose*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<ObjectHandle*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return callVia<s32>(k3_00B67930, game::exe::fn::luaObject::newTable, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline EntityPose* function_12526A3(Word self) { return call<EntityPose*>(0x12526A3, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_8* World_FindClosestBorderZone(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_004C7730, game::exe::fn::planes::nearestExit, self, {a1, a2, a3, a4}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline s32 LuaObject_SetVector3Fields(Word self, Word edx_) { return callRegistersVia<s32>(k3_0088BA30, game::exe::fn::script::BSP_LuaObject_SetVector3Fields, self, edx_); }
}
}
