// xaia0fcf0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xaia0fcf0_types.h"

namespace game::xaia0fcf0 {
constexpr u32 kTable_AiCommand = game::exe::vtable::AiCommand;   // table of functions
constexpr u32 kTable_AiCommand_ = game::exe::vtable::MoveTo;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
