// xsharedbcbc10_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedbcbc10_lc3_types.h"

namespace game::xsharedbcbc10_lc3 {

namespace exe {
inline s32 function_BCB220(Word eax_) { return callWith<s32>(0xBCB220, {{&Cpu::eax, eax_}}, {}); }
inline u32 function_BCB9C0(Word eax_, Word edi_) { return callWith<u32>(0xBCB9C0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline u32 longest_match_fast(Word esi_, Word a1) { return callWith<u32>(0xBCBB40, {{&Cpu::esi, esi_}}, {a1}); }
inline s32 function_BCBC10(Word esi_) { return callWith<s32>(0xBCBC10, {{&Cpu::esi, esi_}}, {}); }
inline s32 adler32(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xBCD720, self, edx_, {a1}); }
inline s32 function_BCDDF0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xBCDDF0, self, edx_, {a1}); }
inline s32 function_BCF720(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBCF720, self, edx_, {a1, a2}); }
}
}
