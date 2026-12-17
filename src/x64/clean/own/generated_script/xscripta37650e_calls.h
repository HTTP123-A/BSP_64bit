// xscripta37650e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta37650e_types.h"

namespace game::xscripta37650e {
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32& g_F8AB7C = global<s32>(game::exe::var::data::data_F8AB7C);
inline u8& g_F8AB80 = global<u8>(game::exe::var::data::data_F8AB80);
inline s32& g_F8AB84 = global<s32>(game::exe::var::data::data_F8AB84);
inline u8& g_F8AB88 = global<u8>(game::exe::var::data::data_F8AB88);
inline s32& g_F8AB8C = global<s32>(game::exe::var::data::data_F8AB8C);
inline u8& g_F8AB90 = global<u8>(game::exe::var::data::data_F8AB90);
namespace exe {
inline AiGroup* AiGroup_FromLuaEntityArgument_placed(const void* arguments) { return callPlaced<AiGroup*>(game::exe::fn::script::BSP_AiGroup_FromLuaEntityArgument, {}, {}, arguments); }
inline s32 AiGroup_Merge(Word self, Word a1) { return callVia<s32>(k3_00A2DB80, game::exe::fn::other::BSP_AiGroup_Merge, self, {a1}); }
inline s32 AiGroup_FillLuaInfo(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::BSP_AiGroup_FillLuaInfo, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return callVia<s32>(k3_00B67930, game::exe::fn::luaObject::newTable, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
