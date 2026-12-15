// xaia0fcf0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xaia0fcf0_types.h"

namespace game::xaia0fcf0 {
constexpr u32 kTable_AiCommand = 0xD22968;   // table of functions
constexpr u32 kTable_AiCommand_ = 0xD22ABC;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
