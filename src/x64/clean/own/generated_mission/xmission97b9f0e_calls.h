// xmission97b9f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmission97b9f0e_types.h"

namespace game::xmission97b9f0e {
constexpr u32 kTable_CommandEventSubscription = 0xD1B770;   // table of functions
constexpr u32 kTable_HitSubscription = 0xD1B73C;   // table of functions
constexpr u32 kTable_KillSubscription = 0xD1B670;   // table of functions
namespace exe {
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return call<s32>(0x4990B0, self, {a1}); }
inline Object_11* RawTreeNode_Allocate18() { return call<Object_11*>(0x4C26B0, 0); }
inline Object_9* function_96BA00() { return call<Object_9*>(0x96BA00, 0); }
inline s32 function_978EF0(Word self, Word a1) { return call<s32>(0x978EF0, self, {a1}); }
}
}
