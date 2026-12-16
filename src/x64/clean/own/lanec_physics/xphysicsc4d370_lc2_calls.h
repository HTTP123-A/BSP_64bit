// xphysicsc4d370_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc4d370_lc2_types.h"

namespace game::xphysicsc4d370_lc2 {

namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DynRing_TriangleWalkClear(Word eax_, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::other::BSP_DynRing_TriangleWalkClear_00C410E0, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
}
}
