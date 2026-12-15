// xsharedbcf720_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedbcf720_lc3_types.h"

namespace game::xsharedbcf720_lc3 {

namespace exe {
inline s32 init_block(Word edx_) { return callRegisters<s32>(0xBCDE20, 0, edx_); }
inline s32 function_BCE780(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBCE780, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BCEA80(Word eax_, Word a1, Word a2) { return callWith<s32>(0xBCEA80, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 set_data_type(Word self) { return call<s32>(0xBCEE90, self); }
inline s32 bi_windup(Word eax_) { return callWith<s32>(0xBCEFC0, {{&Cpu::eax, eax_}}, {}); }
inline s32 function_BCF1C0(Word esi_, Word a1) { return callWith<s32>(0xBCF1C0, {{&Cpu::esi, esi_}}, {a1}); }
inline s32 function_BCF3C0(Word eax_, Word ebx_) { return callWith<s32>(0xBCF3C0, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_BCF490(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBCF490, self, edx_, {a1, a2}); }
}
}
