// xphysicsc4cc90_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc4cc90_lc2_types.h"

namespace game::xphysicsc4cc90_lc2 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DynSap_RemoveEndpoints(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::BSP_DynSap_RemoveEndpoints_00C40800, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 DynSap_RetireEndpointPairs(Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_DynSap_RetireEndpointPairs_00C4C550, {{&Cpu::ebx, ebx_}}, {a1}); }
}
}
