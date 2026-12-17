// xscript88bbc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88bbc0e_types.h"

namespace game::xscript88bbc0e {
constexpr u32 kText_luaMW_LogToFile_failed = game::exe::var::text::luaMW_LogToFile_failed;   // "luaMW_LogToFile failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32& g_F87910 = global<s32>(game::exe::var::data::data_F87910);
inline u8& g_F87914 = global<u8>(game::exe::var::data::data_F87914);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, game::exe::fn::luaStateHolder::construct, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, game::exe::fn::luaStateHolder::destruct, self); }
inline s32 result_sink_collect(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887120, game::exe::fn::ships::result_sink_collect_00887120, self, {a1, a2}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, game::exe::fn::luaScriptOverrideList::construct, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, game::exe::fn::luaVariantVector::tidy, self); }
inline s32 variant_map_walk(Word self) { return callVia<s32>(k3_0088B120, game::exe::fn::other::variant_map_walk_0088b120, self); }
inline s32 variant_array_walk(Word self) { return callVia<s32>(k3_0088BBC0, game::exe::fn::other::variant_array_walk_0088bbc0, self); }
}
}
