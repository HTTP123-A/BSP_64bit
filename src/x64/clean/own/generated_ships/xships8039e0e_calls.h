// xships8039e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships8039e0e_types.h"

namespace game::xships8039e0e {
constexpr u32 kTable_ReconTableScope = game::exe::var::rdata::rdata_D08E5C;   // table of functions
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 ReconTableScope_ConstructNamed(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_ReconTableScope_ConstructNamed, self, {a1, a2}); }
}
}
