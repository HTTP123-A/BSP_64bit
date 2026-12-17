// xscript8ca7b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8ca7b0e_types.h"

namespace game::xscript8ca7b0e {
constexpr u32 kText_luaMW_Scoring_GrantUnlock_failed = game::exe::var::text::luaMW_Scoring_GrantUnlock_failed;   // "luaMW_Scoring_GrantUnlock failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_F88844 = global<s32>(game::exe::var::data::data_F88844);
inline u8& g_F88848 = global<u8>(game::exe::var::data::data_F88848);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline char* LuaObject_ResultCount(Word self) { return callVia<char*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4CDEC0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CDEC0, game::exe::fn::other::fn_4CDEC0, self, {a1, a2, a3}); }
inline s32 STL_NativeStringSetCI_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D0640, game::exe::fn::stl::nativeStringSetCIInsert, self, {a1, a2}); }
inline s32 STL_IntSet_Find_N14(Word self, Word a1, Word a2) { return callVia<s32>(k3_00546840, game::exe::fn::other::STL_IntSet_Find_N14_00546840, self, {a1, a2}); }
}
}
