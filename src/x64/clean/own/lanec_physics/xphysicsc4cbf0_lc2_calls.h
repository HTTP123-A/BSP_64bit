// xphysicsc4cbf0_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc4cbf0_lc2_types.h"

namespace game::xphysicsc4cbf0_lc2 {

namespace exe {
inline s32 DynSap_AppendAxisEndpoints(Word self, Word a1, Word a2) { return call<s32>(0xC40900, self, {a1, a2}); }
inline s32 DynSap_UpdateKeysMoveLeft(Word self, Word edx_, Word eax_) { return callWith<s32>(0xC40B30, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 DynSap_UpdateAxisEndpoints(Word esi_, Word a1, Word a2) { return callWith<s32>(0xC4C700, {{&Cpu::esi, esi_}}, {a1, a2}); }
}
}
