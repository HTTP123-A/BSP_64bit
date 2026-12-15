// xmenubf1f50_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmenubf1f50_lc2_types.h"

namespace game::xmenubf1f50_lc2 {
constexpr u32 kImport_MessageBoxA = 0xCE2348;   // import
constexpr u32 kText_Failure = 0xD68E3C;   // "Failure"
namespace exe {
inline s32 ErrorReporter_ComposeMessage(Word self, Word a1, Word a2) { return call<s32>(0xBF1B50, self, {a1, a2}); }
}
}
