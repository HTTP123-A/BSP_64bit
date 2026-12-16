// xshipsc51740_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshipsc51740_lc2_types.h"

namespace game::xshipsc51740_lc2 {

namespace exe {
inline s32 DYN_ConvexHull_TriangleNormal(Word self, Word edx_, Word eax_, Word esi_) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
}
}
