// xscript97cc40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript97cc40e_types.h"

namespace game::xscript97cc40e {
constexpr u32 kTable_GenerateSubscription = 0xD1B790;   // table of functions
constexpr u32 kTable_HitSubscription = 0xD1B73C;   // table of functions
constexpr u32 kTable_KillSubscription = 0xD1B674;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1AF88;   // table of functions
constexpr u32 kTable_PlayerSubscription = 0xD1B7A0;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_4* RawTreeNode_Allocate18() { return call<Object_4*>(0x4C26B0, 0); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4D1A50, self, {a1, a2, a3, a4, a5}); }
inline Object_5* function_96BA50() { return call<Object_5*>(0x96BA50, 0); }
inline s32 function_971910(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971910, self, {a1, a2, a3, a4, a5}); }
}
}
