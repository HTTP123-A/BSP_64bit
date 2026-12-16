// xships803860e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships803860e_types.h"

namespace game::xships803860e {
constexpr u32 kTable_ReconTableScope = game::exe::var::rdata::rdata_D08E5C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F874C8 = global<s32>(game::exe::var::data::data_F874C8);
namespace exe {
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
