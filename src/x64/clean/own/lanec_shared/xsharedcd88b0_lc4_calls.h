// xsharedcd88b0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd88b0_lc4_types.h"

namespace game::xsharedcd88b0_lc4 {
constexpr u32 kFunction_CE0F80 = 0xCE0F80;
constexpr u32 kFunction_CE0FA0 = 0xCE0FA0;
inline s32& g_10904E8 = global<s32>(0x10904E8);
inline s32& g_10904EC = global<s32>(0x10904EC);
namespace exe {
inline s32 RandomState_Seed(Word self, Word a1) { return call<s32>(0xBF0CF0, self, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
}
}
