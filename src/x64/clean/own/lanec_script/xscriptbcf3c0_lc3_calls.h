// xscriptbcf3c0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscriptbcf3c0_lc3_types.h"

namespace game::xscriptbcf3c0_lc3 {

namespace exe {
inline s32 scan_tree(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::scan_tree, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 function_BCF1C0(Word esi_, Word a1) { return callWith<s32>(game::exe::fn::script::fn_BCF1C0, {{&Cpu::esi, esi_}}, {a1}); }
}
}
