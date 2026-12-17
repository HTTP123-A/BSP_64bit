// xscripta37b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta37b30e_types.h"

namespace game::xscripta37b30e {
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline float* const table_F8A8BC = &global<float>(game::exe::var::data::data_F8A8BC);
inline s32& g_F8AB9C = global<s32>(game::exe::var::data::data_F8AB9C);
inline u8& g_F8ABA0 = global<u8>(game::exe::var::data::data_F8ABA0);
inline s32& g_F8ABA4 = global<s32>(game::exe::var::data::data_F8ABA4);
inline u8& g_F8ABA8 = global<u8>(game::exe::var::data::data_F8ABA8);
namespace exe {
inline s32 Ai_EffectiveGameModeIndex() { return callVia<s32>(k3_009FFC80, game::exe::fn::ai::BSP_Ai_EffectiveGameModeIndex, 0); }
inline s32 AiHintWeight_SetGlobal(Word self, Word a1) { return callVia<s32>(k3_00A07F60, game::exe::fn::other::BSP_AiHintWeight_SetGlobal, self, {a1}); }
inline s32 AiHintWeight_SetForParty(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A07F80, game::exe::fn::other::BSP_AiHintWeight_SetForParty, self, edx_, {a1}); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline AiHintWeight* LuaTable_GetPtrField(Word self) { return callVia<AiHintWeight*>(k3_00888D20, game::exe::fn::script::BSP_LuaTable_GetPtrField, self); }
}
}
