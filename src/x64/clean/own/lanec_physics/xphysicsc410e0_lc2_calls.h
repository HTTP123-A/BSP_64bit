// xphysicsc410e0_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc410e0_lc2_types.h"

namespace game::xphysicsc410e0_lc2 {

namespace exe {
inline s32 DynMath_Barycentric(Word self, Word edx_, Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callWith<s32>(game::exe::fn::other::BSP_DynMath_Barycentric_00C37860, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
