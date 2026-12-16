// xsharedbcbc10_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbcbc10_lc3_types.h"

namespace game::xsharedbcbc10_lc3 {

namespace exe {
inline s32 function_BCB220(Word eax_) { return callWith<s32>(game::exe::fn::script::fn_BCB220, {{&Cpu::eax, eax_}}, {}); }
inline u32 function_BCB9C0(Word eax_, Word edi_) { return callWith<u32>(game::exe::fn::script::fn_BCB9C0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline u32 longest_match_fast(Word esi_, Word a1) { return callWith<u32>(game::exe::fn::other::longest_match_fast, {{&Cpu::esi, esi_}}, {a1}); }
inline s32 function_BCBC10(Word esi_) { return callWith<s32>(game::exe::fn::shared::fn_BCBC10, {{&Cpu::esi, esi_}}, {}); }
inline s32 adler32(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BCD720, game::exe::fn::scene::adler32, self, edx_, {a1}); }
inline s32 function_BCDDF0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BCDDF0, game::exe::fn::scene::fn_BCDDF0, self, edx_, {a1}); }
inline s32 function_BCF720(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BCF720, game::exe::fn::shared::fn_BCF720, self, edx_, {a1, a2}); }
}
}
