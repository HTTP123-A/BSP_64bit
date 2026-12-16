// xsharedbce780_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedbce780_lc3_types.h"

namespace game::xsharedbce780_lc3 {
inline s32* const table_D677C0 = &global<s32>(game::exe::var::rdata::rdata_D677C0);
inline s32* const table_D67848 = &global<s32>(game::exe::var::rdata::rdata_D67848);
inline s32* const table_D68108 = &global<s32>(game::exe::var::rdata::rdata_D68108);
inline s32* const table_D68180 = &global<s32>(game::exe::var::rdata::rdata_D68180);
namespace exe {
inline s32 function_BCE270(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::shared::fn_BCE270, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
}
}
