// xshareda626b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshareda626b0_types.h"

namespace game::xshareda626b0 {
constexpr u32 kText__0 = game::exe::var::rdata::rdata_D57610;   // "-+ #0"
constexpr u32 kText__000 = game::exe::var::rdata::rdata_D575B4;   // "\000"
constexpr u32 kText_all = game::exe::var::text::all;   // "all"
constexpr u32 kText_gfind = game::exe::var::text::gfind;   // "gfind"
constexpr u32 kText_gmatch = game::exe::var::text::gmatch;   // "gmatch"
constexpr u32 kText_index = game::exe::var::text::index;   // "__index"
constexpr u32 kText_invalid_capture_index = game::exe::var::text::invalid_capture_index;   // "invalid capture index"
constexpr u32 kText_invalid_format_repeated_flags = game::exe::var::text::invalid_format_repeated_flags;   // "invalid format (repeated flags)"
constexpr u32 kText_invalid_format_width_or_precision_too_lo = game::exe::var::text::invalid_format_width_or_precision_too_lo;   // "invalid format (width or precision too long)"
constexpr u32 kText_invalid_pattern_capture = game::exe::var::text::invalid_pattern_capture;   // "invalid pattern capture"
constexpr u32 kText_missing_after_f_in_pattern = game::exe::var::text::missing_after_f_in_pattern;   // "missing '[' after '%%f' in pattern"
constexpr u32 kText_os = game::exe::var::text::os;   // "os"
constexpr u32 kText_r = game::exe::var::rdata::rdata_D575BC;   // "\r"
constexpr u32 kText_s_s = game::exe::var::text::s_s_D57750;   // "%s: %s"
constexpr u32 kText_string = game::exe::var::text::string;   // "string"
constexpr u32 kText_too_many_captures = game::exe::var::text::too_many_captures;   // "too many captures"
constexpr u32 kText_unable_to_generate_a_unique_filename = game::exe::var::text::unable_to_generate_a_unique_filename;   // "unable to generate a unique filename"
constexpr u32 kText_unfinished_capture = game::exe::var::text::unfinished_capture;   // "unfinished capture"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D57534;   // "^$*+?.([%-"
inline s32* const table_D576B8 = &global<s32>(game::exe::var::rdata::rdata_D576B8);
namespace exe {
inline Object_4* classend(Word eax_, Word edi_) { return callWith<Object_4*>(game::exe::fn::other::classend, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 match_class(Word eax_, Word edi_) { return callWith<s32>(game::exe::fn::other::match_class, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 matchbracketclass(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::matchbracketclass, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline Object_1* matchbalance(Word self, Word eax_, Word ebx_) { return callWith<Object_1*>(game::exe::fn::other::matchbalance, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_1* max_expand(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_1*>(k3_00A62540, game::exe::fn::other::max_expand, 0, {a1, a2, a3, a4}); }
inline Object_1* min_expand(Word eax_, Word ebx_, Word a1, Word a2) { return callWith<Object_1*>(game::exe::fn::other::min_expand, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline Object_1* start_capture(Word ebx_, Word esi_, Word a1, Word a2) { return callWith<Object_1*>(game::exe::fn::other::start_capture, {{&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2}); }
inline Object_1* end_capture(Word ebx_, Word esi_, Word a1) { return callWith<Object_1*>(game::exe::fn::other::end_capture, {{&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1}); }
inline Object_1* match_capture(Word self, Word eax_, Word a1) { return callWith<Object_1*>(game::exe::fn::other::match_capture, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Object_1* match(Word self, Word edx_, Word a1) { return callRegistersVia<Object_1*>(k3_00A627F0, game::exe::fn::other::match, self, edx_, {a1}); }
inline Object_9* lmemfind(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_9*>(k3_00A62AE0, game::exe::fn::other::lmemfind, 0, {a1, a2, a3, a4}); }
inline s32 push_onecapture(Word edx_, Word eax_, Word esi_, Word edi_) { return callWith<s32>(game::exe::fn::other::push_onecapture, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}, {&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline Object_1* push_captures(Word esi_, Word a1, Word a2) { return callWith<Object_1*>(game::exe::fn::other::push_captures, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline s32 createmetatable(Word esi_) { return callWith<s32>(game::exe::fn::other::createmetatable, {{&Cpu::esi, esi_}}, {}); }
inline s32 os_pushresult(Word esi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::os_pushresult, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67570(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67570, game::exe::fn::other::fn_A67570, self, edx_); }
inline s32 function_A677E0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A677E0, game::exe::fn::other::fn_A677E0, self, edx_); }
inline Object_16* function_A67810(Word self, Word edx_, Word a1) { return callRegistersVia<Object_16*>(k3_00A67810, game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 function_A679C0(Word self) { return callVia<s32>(k3_00A679C0, game::exe::fn::other::fn_A679C0, self); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A679D0, game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline s32 function_A679F0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A679F0, game::exe::fn::other::fn_A679F0, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67A50(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67A50, game::exe::fn::other::fn_A67A50, self, edx_); }
inline s32 function_A67AF0(Word a1, Word a2) { return callVia<s32>(k3_00A67AF0, game::exe::fn::other::fn_A67AF0, 0, {a1, a2}); }
inline s32 function_A67BC0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67BC0, game::exe::fn::other::fn_A67BC0, self, edx_); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67C40, game::exe::fn::other::fn_A67C40, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67D10, game::exe::fn::other::fn_A67D10, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67E40, game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 function_A67F70(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67F70, game::exe::fn::other::fn_A67F70, self, edx_); }
inline s32 function_A698B0(Word a1, Word a2) { return callVia<s32>(k3_00A698B0, game::exe::fn::other::fn_A698B0, 0, {a1, a2}); }
inline s32 function_A69950(Word self, Word a1) { return callVia<s32>(k3_00A69950, game::exe::fn::other::fn_A69950, self, {a1}); }
inline s32 luaL_prepbuffer(Word self) { return callVia<s32>(k3_00A69C00, game::exe::fn::script::luaL_prepbuffer, self); }
inline s32 luaL_addlstring(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A69C30, game::exe::fn::script::luaL_addlstring, self, edx_, {a1}); }
inline s32 luaL_addvalue(Word self) { return callVia<s32>(k3_00A69D00, game::exe::fn::script::luaL_addvalue, self); }
inline s32 function_A6A290(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6A290, game::exe::fn::other::fn_A6A290, self, edx_, {a1}); }
inline Object_1* function_A6A4E0(Word self, Word edx_, Word a1) { return callRegistersVia<Object_1*>(k3_00A6A4E0, game::exe::fn::other::fn_A6A4E0, self, edx_, {a1}); }
inline s32 function_A6A540(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A6A540, game::exe::fn::other::fn_A6A540, self, edx_, {a1, a2}); }
inline float luaL_checknumber(Word self, Word edx_) { return callFloatRegistersVia(k3_00A6A5A0, game::exe::fn::other::luaL_checknumber, self, edx_); }
inline float luaL_optnumber(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_00A6A620, game::exe::fn::other::luaL_optnumber, self, edx_, {a1, a2}); }
inline s32 luaL_optinteger(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6A6C0, game::exe::fn::other::luaL_optinteger, self, edx_, {a1}); }
inline s32 function_A6A950(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A6A950, game::exe::fn::shared::fn_A6A950, self, edx_, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6AA00, game::exe::fn::other::luaLRegister, self, edx_, {a1}); }
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9280, game::exe::fn::other::strncpy, 0, {a1, a2, a3}); }
inline s32 memchr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFA700, game::exe::fn::other::memchr, 0, {a1, a2, a3}); }
inline s32 clock() { return call<s32>(game::exe::fn::other::clock, 0); }
inline s32 function_BFD8A1(Word a1) { return callVia<s32>(k3_00BFD8A1, game::exe::fn::other::fn_BFD8A1, 0, {a1}); }
inline u8 strpbrk(Word a1, Word a2) { return callVia<u8>(k3_00BFF1D0, game::exe::fn::other::strpbrk, 0, {a1, a2}); }
inline float function_BFF210(Word a1, Word a2, Word a3, Word a4) { return callFloatVia(k3_00BFF210, game::exe::fn::other::fn_BFF210, 0, {a1, a2, a3, a4}); }
inline s32 function_BFFA8A(Word a1) { return callVia<s32>(k3_00BFFA8A, game::exe::fn::other::fn_BFFA8A, 0, {a1}); }
inline s32* unmatched() { return call<s32*>(game::exe::fn::other::LIBCRT_unmatched_00bffb8b, 0); }
inline s32 function_BFFD99(Word a1) { return call<s32>(game::exe::fn::other::fn_BFFD99, 0, {a1}); }
inline s32 function_BFFDC8(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFFDC8, 0, {a1, a2}); }
inline s32 function_C000D5(Word a1) { return call<s32>(game::exe::fn::other::fn_C000D5, 0, {a1}); }
inline s32 function_C004F8(Word a1) { return call<s32>(game::exe::fn::other::fn_C004F8, 0, {a1}); }
inline s32 function_C027AC(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C027AC, 0, {a1, a2}); }
}
}
