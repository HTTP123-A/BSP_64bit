// xshareda626b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshareda626b0_types.h"

namespace game::xshareda626b0 {
constexpr u32 kText__0 = 0xD57610;   // "-+ #0"
constexpr u32 kText__000 = 0xD575B4;   // "\000"
constexpr u32 kText_all = 0xCE3954;   // "all"
constexpr u32 kText_gfind = 0xD57368;   // "gfind"
constexpr u32 kText_gmatch = 0xD57360;   // "gmatch"
constexpr u32 kText_index = 0xD5763C;   // "__index"
constexpr u32 kText_invalid_capture_index = 0xD57460;   // "invalid capture index"
constexpr u32 kText_invalid_format_repeated_flags = 0xD575F0;   // "invalid format (repeated flags)"
constexpr u32 kText_invalid_format_width_or_precision_too_lo = 0xD575C0;   // "invalid format (width or precision too long)"
constexpr u32 kText_invalid_pattern_capture = 0xD57478;   // "invalid pattern capture"
constexpr u32 kText_missing_after_f_in_pattern = 0xD574FC;   // "missing '[' after '%%f' in pattern"
constexpr u32 kText_os = 0xCF833C;   // "os"
constexpr u32 kText_r = 0xD575BC;   // "\r"
constexpr u32 kText_s_s = 0xD57750;   // "%s: %s"
constexpr u32 kText_string = 0xCF8334;   // "string"
constexpr u32 kText_too_many_captures = 0xD574E8;   // "too many captures"
constexpr u32 kText_unable_to_generate_a_unique_filename = 0xD57758;   // "unable to generate a unique filename"
constexpr u32 kText_unfinished_capture = 0xD57520;   // "unfinished capture"
constexpr u32 kText_x = 0xD57534;   // "^$*+?.([%-"
inline s32* const table_D576B8 = &global<s32>(0xD576B8);
namespace exe {
inline Object_4* classend(Word eax_, Word edi_) { return callWith<Object_4*>(0xA62250, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 match_class(Word eax_, Word edi_) { return callWith<s32>(0xA622C0, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 matchbracketclass(Word eax_, Word a1, Word a2) { return callWith<s32>(0xA623D0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline Object_1* matchbalance(Word self, Word eax_, Word ebx_) { return callWith<Object_1*>(0xA624D0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_1* max_expand(Word a1, Word a2, Word a3, Word a4) { return call<Object_1*>(0xA62540, 0, {a1, a2, a3, a4}); }
inline Object_1* min_expand(Word eax_, Word ebx_, Word a1, Word a2) { return callWith<Object_1*>(0xA625D0, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline Object_1* start_capture(Word ebx_, Word esi_, Word a1, Word a2) { return callWith<Object_1*>(0xA62660, {{&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2}); }
inline Object_1* end_capture(Word ebx_, Word esi_, Word a1) { return callWith<Object_1*>(0xA626B0, {{&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1}); }
inline Object_1* match_capture(Word self, Word eax_, Word a1) { return callWith<Object_1*>(0xA62710, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Object_1* match(Word self, Word edx_, Word a1) { return callRegisters<Object_1*>(0xA627F0, self, edx_, {a1}); }
inline Object_9* lmemfind(Word a1, Word a2, Word a3, Word a4) { return call<Object_9*>(0xA62AE0, 0, {a1, a2, a3, a4}); }
inline s32 push_onecapture(Word edx_, Word eax_, Word esi_, Word edi_) { return callWith<s32>(0xA62BE0, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline Object_1* push_captures(Word esi_, Word a1, Word a2) { return callWith<Object_1*>(0xA62C50, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline s32 createmetatable(Word esi_) { return callWith<s32>(0xA638A0, {{&Cpu::esi, esi_}}, {}); }
inline s32 os_pushresult(Word esi_, Word a1, Word a2) { return callWith<s32>(0xA639B0, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67570(Word self, Word edx_) { return callRegisters<s32>(0xA67570, self, edx_); }
inline s32 function_A677E0(Word self, Word edx_) { return callRegisters<s32>(0xA677E0, self, edx_); }
inline Object_16* function_A67810(Word self, Word edx_, Word a1) { return callRegisters<Object_16*>(0xA67810, self, edx_, {a1}); }
inline s32 function_A679C0(Word self) { return call<s32>(0xA679C0, self); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return call<s32>(0xA679D0, self, {a1, a2}); }
inline s32 function_A679F0(Word self, Word edx_) { return callRegisters<s32>(0xA679F0, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67A10, self, edx_, {a1}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegisters<s32>(0xA67A50, self, edx_); }
inline s32 function_A67AF0(Word a1, Word a2) { return call<s32>(0xA67AF0, 0, {a1, a2}); }
inline s32 function_A67BC0(Word self, Word edx_) { return callRegisters<s32>(0xA67BC0, self, edx_); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67C40, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67D10, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67E40, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegisters<s32>(0xA67F70, self, edx_); }
inline s32 function_A698B0(Word a1, Word a2) { return call<s32>(0xA698B0, 0, {a1, a2}); }
inline s32 function_A69950(Word self, Word a1) { return call<s32>(0xA69950, self, {a1}); }
inline s32 luaL_prepbuffer(Word self) { return call<s32>(0xA69C00, self); }
inline s32 luaL_addlstring(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA69C30, self, edx_, {a1}); }
inline s32 luaL_addvalue(Word self) { return call<s32>(0xA69D00, self); }
inline s32 function_A6A290(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A290, self, edx_, {a1}); }
inline Object_1* function_A6A4E0(Word self, Word edx_, Word a1) { return callRegisters<Object_1*>(0xA6A4E0, self, edx_, {a1}); }
inline s32 function_A6A540(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA6A540, self, edx_, {a1, a2}); }
inline float luaL_checknumber(Word self, Word edx_) { return callFloatRegisters(0xA6A5A0, self, edx_); }
inline float luaL_optnumber(Word self, Word edx_, Word a1, Word a2) { return callFloatRegisters(0xA6A620, self, edx_, {a1, a2}); }
inline s32 luaL_optinteger(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A6C0, self, edx_, {a1}); }
inline s32 function_A6A950(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA6A950, self, edx_, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6AA00, self, edx_, {a1}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBF9280, 0, {a1, a2, a3}); }
inline s32 memchr(Word a1, Word a2, Word a3) { return call<s32>(0xBFA700, 0, {a1, a2, a3}); }
inline s32 clock() { return call<s32>(0xBFD2C7, 0); }
inline s32 function_BFD8A1(Word a1) { return call<s32>(0xBFD8A1, 0, {a1}); }
inline u8 strpbrk(Word a1, Word a2) { return call<u8>(0xBFF1D0, 0, {a1, a2}); }
inline float function_BFF210(Word a1, Word a2, Word a3, Word a4) { return callFloat(0xBFF210, 0, {a1, a2, a3, a4}); }
inline s32 function_BFFA8A(Word a1) { return call<s32>(0xBFFA8A, 0, {a1}); }
inline s32* unmatched() { return call<s32*>(0xBFFB8B, 0); }
inline s32 function_BFFD99(Word a1) { return call<s32>(0xBFFD99, 0, {a1}); }
inline s32 function_BFFDC8(Word a1, Word a2) { return call<s32>(0xBFFDC8, 0, {a1, a2}); }
inline s32 function_C000D5(Word a1) { return call<s32>(0xC000D5, 0, {a1}); }
inline s32 function_C004F8(Word a1) { return call<s32>(0xC004F8, 0, {a1}); }
inline s32 function_C027AC(Word a1, Word a2) { return call<s32>(0xC027AC, 0, {a1, a2}); }
}
}
