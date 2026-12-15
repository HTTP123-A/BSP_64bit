// xnetworka4d554_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetworka4d554_types.h"

namespace game::xnetworka4d554 {
constexpr u32 kImport_CreateToolhelp32Snapshot = 0xCE21D8;   // import
constexpr u32 kImport_Process32FirstW = 0xCE21E0;   // import
constexpr u32 kImport_Process32NextW = 0xCE21E4;   // import
constexpr u32 kImport_xlive_22 = 0xCE26A0;   // import
constexpr u32 kImport_xlive_5008 = 0xCE271C;   // import
constexpr u32 kImport_xlive_5022 = 0xCE26E4;   // import
constexpr u32 kImport_xlive_5276 = 0xCE2728;   // import
constexpr u32 kImport_xlive_5304 = 0xCE26D8;   // import
constexpr u32 kImport_xlive_5305 = 0xCE26DC;   // import
constexpr u32 kImport_xlive_5307 = 0xCE26D0;   // import
constexpr u32 kImport_xlive_5314 = 0xCE2714;   // import
constexpr u32 kImport_xlive_5319 = 0xCE272C;   // import
constexpr u32 kImport_xlive_5344 = 0xCE26CC;   // import
constexpr u32 kImport_xlive_5345 = 0xCE26D4;   // import
constexpr u32 kImport_xlive_70 = 0xCE2724;   // import
constexpr u32 kText_debug = 0xCF8324;   // "debug"
constexpr u32 kText_fmod = 0xD571EC;   // "fmod"
constexpr u32 kText_huge = 0xD57324;   // "huge"
constexpr u32 kText_malformed_pattern_ends_with = 0xD57490;   // "malformed pattern (ends with '%%')"
constexpr u32 kText_malformed_pattern_missing = 0xD574B4;   // "malformed pattern (missing ']')"
constexpr u32 kText_math = 0xCF832C;   // "math"
constexpr u32 kText_mod = 0xD57320;   // "mod"
constexpr u32 kText_pi = 0xD5732C;   // "pi"
constexpr u32 kText_too_many_captures = 0xD574E8;   // "too many captures"
constexpr u32 kText_unbalanced_pattern = 0xD574D4;   // "unbalanced pattern"
inline double& g_E15870 = global<double>(0xE15870);
namespace exe {
inline s32 match_class(Word eax_, Word edi_) { return callWith<s32>(0xA622C0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 matchbracketclass(Word eax_, Word a1, Word a2) { return callWith<s32>(0xA623D0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 match(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA627F0, self, edx_, {a1}); }
inline s32 function_A67570(Word self, Word edx_) { return callRegisters<s32>(0xA67570, self, edx_); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return call<s32>(0xA679D0, self, {a1, a2}); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67C40, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67E40, self, edx_, {a1}); }
inline s32 function_A698B0(Word a1, Word a2) { return call<s32>(0xA698B0, 0, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6AA00, self, edx_, {a1}); }
inline s32 function_BF9611(Word a1) { return call<s32>(0xBF9611, 0, {a1}); }
inline s32 function_BFD737(Word a1) { return call<s32>(0xBFD737, 0, {a1}); }
inline s32 function_BFD7B1(Word a1) { return call<s32>(0xBFD7B1, 0, {a1}); }
inline s32 function_BFD829(Word a1) { return call<s32>(0xBFD829, 0, {a1}); }
inline s32 function_BFD8A1(Word a1) { return call<s32>(0xBFD8A1, 0, {a1}); }
inline s32 function_BFD91E(Word a1) { return call<s32>(0xBFD91E, 0, {a1}); }
inline s32 function_BFD998(Word a1) { return call<s32>(0xBFD998, 0, {a1}); }
inline s32 function_BFDA10(Word a1) { return call<s32>(0xBFDA10, 0, {a1}); }
inline s32 function_BFDA8D(Word a1) { return call<s32>(0xBFDA8D, 0, {a1}); }
inline s32 function_BFDC05(Word a1) { return call<s32>(0xBFDC05, 0, {a1}); }
}
}
