// xships803860e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships803860e_types.h"

namespace game::xships803860e {
constexpr u32 kTable_ReconTableScope = 0xD08E5C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_F874C8 = global<s32>(0xF874C8);
namespace exe {
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
