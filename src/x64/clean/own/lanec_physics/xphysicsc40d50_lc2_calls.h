// xphysicsc40d50_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc40d50_lc2_types.h"

namespace game::xphysicsc40d50_lc2 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 DynRadix_RemoveSlot(Word eax_, Word esi_) { return callWith<s32>(game::exe::fn::other::BSP_DynRadix_RemoveSlot_00C40CC0, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
}
}
