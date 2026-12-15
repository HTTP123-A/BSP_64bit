// xscriptb662f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscriptb662f0e_types.h"

namespace game::xscriptb662f0e {
constexpr u32 kTable_LuaFundamentals = 0xD62C18;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_108FF1C = global<s32>(0x108FF1C);
namespace exe {
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline float lua_tonumber(Word self, Word edx_) { return callFloatRegisters(0xA67770, self, edx_); }
inline s32 function_A677E0(Word self, Word edx_) { return callRegisters<s32>(0xA677E0, self, edx_); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
