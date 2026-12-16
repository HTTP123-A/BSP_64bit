// xphysicsc4cbb0_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc4cbb0_lc2_types.h"

namespace game::xphysicsc4cbb0_lc2 {

namespace exe {
inline s32 DynSap_UpdateAxisEndpoints(Word esi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_DynSap_UpdateAxisEndpoints_00C4C700, {{&Cpu::esi, esi_}}, {a1, a2}); }
}
}
