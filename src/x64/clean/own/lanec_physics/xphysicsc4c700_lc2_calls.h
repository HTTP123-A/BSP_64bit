// xphysicsc4c700_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc4c700_lc2_types.h"

namespace game::xphysicsc4c700_lc2 {

namespace exe {
inline s32 DynPairStorage_AddPair(Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_DynPairStorage_AddPair_00C40A30, {{&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 DynPairStorage_RetirePair(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_DynPairStorage_RetirePair_00C4C5D0, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
