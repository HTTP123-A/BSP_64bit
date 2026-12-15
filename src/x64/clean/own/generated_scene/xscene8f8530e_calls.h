// xscene8f8530e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene8f8530e_types.h"

namespace game::xscene8f8530e {
constexpr u32 kTable_SpawnRefFrame = 0xD16AA4;   // table of functions
inline s32& g_CE221C = global<s32>(0xCE221C);
namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
}
}
