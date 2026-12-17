// xscript8ab850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8ab850e_types.h"

namespace game::xscript8ab850e {
constexpr u32 kTable_SessionMessage76 = game::exe::var::rdata::rdata_D02CA4;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_luaMW_FailureRepairEnable_failed = game::exe::var::text::luaMW_FailureRepairEnable_failed;   // "luaMW_FailureRepairEnable failed:"
constexpr u32 kText_luaMW_Save_failed = game::exe::var::text::luaMW_Save_failed;   // "luaMW_Save failed:"
constexpr u32 kText_luaMW_SetRoleAvailable_failed = game::exe::var::text::luaMW_SetRoleAvailable_failed;   // "luaMW_SetRoleAvailable failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_F88178 = global<s32>(game::exe::var::data::data_F88178);
inline u8& g_F8817C = global<u8>(game::exe::var::data::data_F8817C);
inline s32& g_F881F8 = global<s32>(game::exe::var::data::data_F881F8);
inline u8& g_F881FC = global<u8>(game::exe::var::data::data_F881FC);
namespace exe {
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline Session* LuaObject_GetInteger(Word self) { return callVia<Session*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline Session* LuaObject_ResultCount(Word self) { return callVia<Session*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaTable* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaTable*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 Game_AssignPartyPlayerSlots(Word self, Word a1) { return callVia<s32>(k3_004C3840, game::exe::fn::mission::shareUnits, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline Session* ObjectHandle_FromLuaTable(Word self) { return callVia<Session*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline Session* LuaTable_GetPtrField(Word self) { return callVia<Session*>(k3_00888D20, game::exe::fn::script::BSP_LuaTable_GetPtrField, self); }
inline s32 RepairTask_SetFailureRepairEnabled(Word self, Word a1) { return callVia<s32>(k3_00939FE0, game::exe::fn::repairTask::setFailureRepairEnabled, self, {a1}); }
}
}
