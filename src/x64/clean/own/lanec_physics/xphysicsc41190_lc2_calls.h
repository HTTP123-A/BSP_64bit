// xphysicsc41190_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc41190_lc2_types.h"

namespace game::xphysicsc41190_lc2 {

namespace exe {
inline s32 DynMath_Ccw(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00C377F0, game::exe::fn::other::BSP_DynMath_Ccw_00C377F0, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 DynRing_TriangleWalkClear(Word eax_, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::other::BSP_DynRing_TriangleWalkClear_00C410E0, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
}
}
