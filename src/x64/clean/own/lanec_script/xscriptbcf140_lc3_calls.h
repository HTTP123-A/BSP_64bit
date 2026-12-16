// xscriptbcf140_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscriptbcf140_lc3_types.h"

namespace game::xscriptbcf140_lc3 {

namespace exe {
inline s32 pqdownheap__prov(Word eax_, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::pqdownheap_prov, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 gen_bitlen__prov(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::gen_bitlen_prov, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 gen_codes__prov(Word edx_, Word ebx_, Word edi_) { return callWith<s32>(game::exe::fn::other::gen_codes_prov, {{&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
}
}
