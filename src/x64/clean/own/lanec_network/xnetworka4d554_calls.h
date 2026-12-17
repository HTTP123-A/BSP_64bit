// xnetworka4d554_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka4d554_types.h"

namespace game::xnetworka4d554 {
constexpr u32 kImport_CreateToolhelp32Snapshot = game::exe::var::import::kernel32_CreateToolhelp32Snapshot;   // import
constexpr u32 kImport_Process32FirstW = game::exe::var::import::kernel32_Process32FirstW;   // import
constexpr u32 kImport_Process32NextW = game::exe::var::import::kernel32_Process32NextW;   // import
constexpr u32 kImport_xlive_22 = game::exe::var::import::xlive_ordinal_22;   // import
constexpr u32 kImport_xlive_5008 = game::exe::var::import::xlive_ordinal_5008;   // import
constexpr u32 kImport_xlive_5022 = game::exe::var::import::xlive_ordinal_5022;   // import
constexpr u32 kImport_xlive_5276 = game::exe::var::import::xlive_ordinal_5276;   // import
constexpr u32 kImport_xlive_5304 = game::exe::var::import::xlive_ordinal_5304;   // import
constexpr u32 kImport_xlive_5305 = game::exe::var::import::xlive_ordinal_5305;   // import
constexpr u32 kImport_xlive_5307 = game::exe::var::import::xlive_ordinal_5307;   // import
constexpr u32 kImport_xlive_5314 = game::exe::var::import::xlive_ordinal_5314;   // import
constexpr u32 kImport_xlive_5319 = game::exe::var::import::xlive_ordinal_5319;   // import
constexpr u32 kImport_xlive_5344 = game::exe::var::import::xlive_ordinal_5344;   // import
constexpr u32 kImport_xlive_5345 = game::exe::var::import::xlive_ordinal_5345;   // import
constexpr u32 kImport_xlive_70 = game::exe::var::import::xlive_ordinal_70;   // import
constexpr u32 kText_debug = game::exe::var::text::debug_CF8324;   // "debug"
constexpr u32 kText_fmod = game::exe::var::text::fmod;   // "fmod"
constexpr u32 kText_huge = game::exe::var::text::huge;   // "huge"
constexpr u32 kText_malformed_pattern_ends_with = game::exe::var::text::malformed_pattern_ends_with;   // "malformed pattern (ends with '%%')"
constexpr u32 kText_malformed_pattern_missing = game::exe::var::text::malformed_pattern_missing;   // "malformed pattern (missing ']')"
constexpr u32 kText_math = game::exe::var::text::math;   // "math"
constexpr u32 kText_mod = game::exe::var::text::mod;   // "mod"
constexpr u32 kText_pi = game::exe::var::text::pi;   // "pi"
constexpr u32 kText_too_many_captures = game::exe::var::text::too_many_captures;   // "too many captures"
constexpr u32 kText_unbalanced_pattern = game::exe::var::text::unbalanced_pattern;   // "unbalanced pattern"
inline double& g_E15870 = global<double>(game::exe::var::data::data_E15870);
namespace exe {
inline s32 match_class(Word eax_, Word edi_) { return callWith<s32>(game::exe::fn::other::match_class, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 matchbracketclass(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::matchbracketclass, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 match(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A627F0, game::exe::fn::other::match, self, edx_, {a1}); }
inline s32 function_A67570(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67570, game::exe::fn::other::fn_A67570, self, edx_); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A679D0, game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67C40, game::exe::fn::other::fn_A67C40, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67E40, game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 function_A698B0(Word a1, Word a2) { return callVia<s32>(k3_00A698B0, game::exe::fn::other::fn_A698B0, 0, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6AA00, game::exe::fn::other::luaLRegister, self, edx_, {a1}); }
inline s32 function_BF9611(Word a1) { return callVia<s32>(k3_00BF9611, game::exe::fn::other::fn_BF9611, 0, {a1}); }
inline s32 function_BFD737(Word a1) { return callVia<s32>(k3_00BFD737, game::exe::fn::other::fn_BFD737, 0, {a1}); }
inline s32 function_BFD7B1(Word a1) { return callVia<s32>(k3_00BFD7B1, game::exe::fn::other::fn_BFD7B1, 0, {a1}); }
inline s32 function_BFD829(Word a1) { return callVia<s32>(k3_00BFD829, game::exe::fn::other::fn_BFD829, 0, {a1}); }
inline s32 function_BFD8A1(Word a1) { return callVia<s32>(k3_00BFD8A1, game::exe::fn::other::fn_BFD8A1, 0, {a1}); }
inline s32 function_BFD91E(Word a1) { return callVia<s32>(k3_00BFD91E, game::exe::fn::other::fn_BFD91E, 0, {a1}); }
inline s32 function_BFD998(Word a1) { return callVia<s32>(k3_00BFD998, game::exe::fn::other::fn_BFD998, 0, {a1}); }
inline s32 function_BFDA10(Word a1) { return callVia<s32>(k3_00BFDA10, game::exe::fn::other::fn_BFDA10, 0, {a1}); }
inline s32 function_BFDA8D(Word a1) { return callVia<s32>(k3_00BFDA8D, game::exe::fn::other::fn_BFDA8D, 0, {a1}); }
inline s32 function_BFDC05(Word a1) { return callVia<s32>(k3_00BFDC05, game::exe::fn::other::fn_BFDC05, 0, {a1}); }
}
}
