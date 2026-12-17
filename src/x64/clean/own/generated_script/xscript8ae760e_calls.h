// xscript8ae760e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8ae760e_types.h"

namespace game::xscript8ae760e {
constexpr u32 kText_luaMW_GetAirbaseOrders_failed = game::exe::var::text::luaMW_GetAirbaseOrders_failed;   // "luaMW_GetAirbaseOrders failed:"
constexpr u32 kText_luaMW_SetAirbaseOrders_failed = game::exe::var::text::luaMW_SetAirbaseOrders_failed;   // "luaMW_SetAirbaseOrders failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32& g_F88248 = global<s32>(game::exe::var::data::data_F88248);
inline u8& g_F8824C = global<u8>(game::exe::var::data::data_F8824C);
inline s32& g_F88250 = global<s32>(game::exe::var::data::data_F88250);
inline u8& g_F88254 = global<u8>(game::exe::var::data::data_F88254);
namespace exe {
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline AirOpsBlock* LuaObject_ResultCount(Word self) { return callVia<AirOpsBlock*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return callVia<s32>(k3_00B66450, game::exe::fn::planes::pushYesNo, self, {a1}); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return callVia<s32>(k3_00B664B0, game::exe::fn::planes::pushNumber, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline AirOpsBlock* LuaObject_Destruct(Word self, Word eax_) { return callWith<AirOpsBlock*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<ObjectHandle*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline AirOpsBlock* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOpsBlock*>(k3_006BCD20, game::exe::fn::planes::airBaseOf, self, edx_); }
inline AirOpsBlock* AirOpsBlock_SetOrders(Word self, Word a1, Word a2, Word a3) { return callVia<AirOpsBlock*>(k3_006BF650, game::exe::fn::airOpsBlock::setOrders, self, {a1, a2, a3}); }
inline AirOps* ObjectHandle_FromLuaTable(Word self) { return callVia<AirOps*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
}
}
