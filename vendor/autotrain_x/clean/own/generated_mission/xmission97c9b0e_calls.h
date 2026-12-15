// xmission97c9b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmission97c9b0e_types.h"

namespace game::xmission97c9b0e {
constexpr u32 kTable_KillSubscription = 0xD1AF88;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4D1A50, self, {a1, a2, a3, a4, a5}); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971840, self, {a1, a2, a3, a4, a5}); }
}
}
