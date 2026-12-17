// xscript898490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript898490e_types.h"

namespace game::xscript898490e {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding3;   // table of functions
constexpr u32 kTable_LuaBinding_ = game::exe::vtable::LuaBinding4;   // table of functions
constexpr u32 kTable_LuaBinding__ = game::exe::vtable::LuaBinding5;   // table of functions
constexpr u32 kTable_LuaBinding___ = game::exe::vtable::LuaBinding6;   // table of functions
constexpr u32 kText_luaMW_ClearThink_failed = game::exe::var::text::luaMW_ClearThink_failed;   // "luaMW_ClearThink failed:"
constexpr u32 kText_luaMW_CreateScript_failed = game::exe::var::text::luaMW_CreateScript_failed;   // "luaMW_CreateScript failed:"
constexpr u32 kText_luaMW_JoinFormation_failed = game::exe::var::text::luaMW_JoinFormation_failed;   // "luaMW_JoinFormation failed:"
constexpr u32 kText_luaMW_Order_failed = game::exe::var::text::luaMW_Order_failed;   // "luaMW_Order failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline s32& g_F87C70 = global<s32>(game::exe::var::data::data_F87C70);
inline u8& g_F87C74 = global<u8>(game::exe::var::data::data_F87C74);
inline s32& g_F87C80 = global<s32>(game::exe::var::data::data_F87C80);
inline u8& g_F87C84 = global<u8>(game::exe::var::data::data_F87C84);
inline s32& g_F87CD8 = global<s32>(game::exe::var::data::data_F87CD8);
inline u8& g_F87CDC = global<u8>(game::exe::var::data::data_F87CDC);
inline s32& g_F87D00 = global<s32>(game::exe::var::data::data_F87D00);
inline u8& g_F87D04 = global<u8>(game::exe::var::data::data_F87D04);
namespace exe {
inline s32 LuaStateOwner_GetTop(Word self) { return callVia<s32>(k3_00B65EB0, game::exe::fn::script::BSP_LuaStateOwner_GetTop, self); }
inline CommandRegistry* LuaObject_GetString(Word self) { return callVia<CommandRegistry*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline char* LuaObject_PushValue(Word self) { return callVia<char*>(k3_00B663D0, game::exe::fn::lua::push, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline char* LuaObject_ResultCount(Word self) { return callVia<char*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<ObjectHandle*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B678E0, game::exe::fn::lua::byString, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByLiteral(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67910, game::exe::fn::lua::byText, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline GameEntity* operator_new(Word a1) { return call<GameEntity*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline char* CommandRegistry_FindByName(Word self) { return callVia<char*>(k3_00467170, game::exe::fn::commandRegistry::findByName, self); }
inline s32 Entity_RequestJoinFormation(Word self, Word a1) { return callVia<s32>(k3_0077C8D0, game::exe::fn::entity::requestJoinFormation, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline char* ObjectHandle_FromLuaTable(Word self) { return callVia<char*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline char* LuaObject_ReadCommandTarget(Word self, Word edx_) { return callRegistersVia<char*>(k3_0088A810, game::exe::fn::ai::BSP_LuaObject_ReadCommandTarget, self, edx_); }
inline s32 SentityInitNow(Word self, Word edx_) { return callRegistersVia<s32>(k3_00927610, game::exe::fn::script::initNowCall, self, edx_); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, game::exe::fn::units::constructEntity, self, {a1, a2}); }
inline s32 MissionEntity_RegisterLuaScript(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::missionEntity::registerLuaScript, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
}
}
