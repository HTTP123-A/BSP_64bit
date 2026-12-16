// xmenubf1f50_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmenubf1f50_lc2_types.h"

namespace game::xmenubf1f50_lc2 {
constexpr u32 kImport_MessageBoxA = game::exe::var::import::user32_MessageBoxA;   // import
constexpr u32 kText_Failure = game::exe::var::text::Failure;   // "Failure"
namespace exe {
inline s32 ErrorReporter_ComposeMessage(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_ErrorReporter_ComposeMessage, self, {a1, a2}); }
}
}
