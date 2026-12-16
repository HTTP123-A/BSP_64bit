// xscript885a30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript885a30e_types.h"

namespace game::xscript885a30e {

namespace exe {
inline s32 variant_append_text(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::variant_append_text_008855b0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
