// xscript884460e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript884460e_types.h"

namespace game::xscript884460e {
constexpr u32 kTable_MissionLua = game::exe::var::rdata::rdata_D0E6F4;   // table of functions
constexpr u32 kText_PC_true = game::exe::var::text::PC_true;   // "PC=true"
constexpr u32 kText_Scripts_fundamentals_lua = game::exe::var::text::Scripts_fundamentals_lua;   // "Scripts\fundamentals.lua"
inline Ref<LuaFundamentals>& g_E0B7BC = global<Ref<LuaFundamentals>>(game::exe::var::data::data_E0B7BC);
namespace exe {
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 LuaMachine_RegisterGlobalFunction(Word self, Word a1, Word a2) { return callVia<s32>(k3_006B8610, game::exe::fn::script::BSP_LuaMachine_RegisterGlobalFunction, self, {a1, a2}); }
inline LuaMachine* LuaMachine_Construct(Word self) { return callVia<LuaMachine*>(k3_006B8740, game::exe::fn::script::BSP_LuaMachine_Construct, self); }
inline s32 LuaMachine_RunChunk(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_006B89F0, game::exe::fn::models::BSP_LuaMachine_RunChunk, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 native_string_compare(Word self, Word a1) { return callVia<s32>(k3_008840B0, game::exe::fn::other::native_string_compare_008840b0, self, {a1}); }
inline Object_11* LuaFundamentals_GetSingleton(Word self) { return callVia<Object_11*>(k3_00884770, game::exe::fn::script::BSP_LuaFundamentals_GetSingleton, self); }
}
}
