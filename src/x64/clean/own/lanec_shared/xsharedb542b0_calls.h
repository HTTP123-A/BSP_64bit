// xsharedb542b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedb542b0_types.h"

namespace game::xsharedb542b0 {
constexpr u32 kTable_MshdLodPhase = 0xD621F0;   // table of functions
namespace exe {
inline s32 MshdVersionPointers_Resize(Word self, Word a1) { return call<s32>(0xB56420, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
