// xscriptb662f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb662f0e_types.h"

namespace game::xscriptb662f0e {
constexpr u32 kTable_LuaFundamentals = game::exe::var::rdata::rdata_D62C18;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_108FF1C = global<s32>(game::exe::var::data::data_108FF1C);
namespace exe {
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline float lua_tonumber(Word self, Word edx_) { return callFloatRegistersVia(k3_00A67770, game::exe::fn::other::lua_tonumber, self, edx_); }
inline s32 function_A677E0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A677E0, game::exe::fn::other::fn_A677E0, self, edx_); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
