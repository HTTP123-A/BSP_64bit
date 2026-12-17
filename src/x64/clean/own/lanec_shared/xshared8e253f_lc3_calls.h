// xshared8e253f_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared8e253f_lc3_types.h"

namespace game::xshared8e253f_lc3 {
constexpr u32 kText_Snl = game::exe::var::text::Snl;   // "Snl"
constexpr u32 kText_d = game::exe::var::rdata::rdata_D57174;   // "%d:"
constexpr u32 kText_in_function_s = game::exe::var::text::in_function_s;   // " in function '%s'"
constexpr u32 kText_in_function_s_d = game::exe::var::text::in_function_s_d;   // " in function <%s:%d>"
constexpr u32 kText_in_main_chunk = game::exe::var::text::in_main_chunk;   // " in main chunk"
constexpr u32 kText_s = game::exe::var::rdata::rdata_D57178;   // "%s:"
constexpr u32 kText_stack_traceback = game::exe::var::text::stack_traceback;   // "stack traceback:"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D57184;   // "\n	..."
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D57180;   // "\n	"
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_D57134;   // " ?"
namespace exe {
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 function_A67600(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67600, game::exe::fn::other::fn_A67600, self, edx_); }
inline s32 function_A67630(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67630, game::exe::fn::other::fn_A67630, self, edx_); }
inline s32 function_A677A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A677A0, game::exe::fn::other::fn_A677A0, self, edx_); }
inline s32 function_A67930(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67930, game::exe::fn::other::fn_A67930, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67AF0(Word a1, Word a2) { return callVia<s32>(k3_00A67AF0, game::exe::fn::other::fn_A67AF0, 0, {a1, a2}); }
inline s32 function_A683D0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A683D0, game::exe::fn::other::fn_A683D0, self, edx_); }
inline s32 function_A6AB10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6AB10, game::exe::fn::other::fn_A6AB10, self, edx_, {a1}); }
inline s32 function_A6B840(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B840, game::exe::fn::other::fn_A6B840, self, edx_, {a1}); }
}
}
