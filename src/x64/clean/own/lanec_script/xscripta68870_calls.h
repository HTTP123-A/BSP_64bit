// xscripta68870_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta68870_types.h"

namespace game::xscripta68870 {
constexpr u32 kFunction_f_parser = game::exe::fn::other::f_parser;
constexpr u32 kFunction_getF = game::exe::fn::other::getF;
constexpr u32 kText_cannot_s_s_s = game::exe::var::text::cannot_s_s_s;   // "cannot %s %s: %s"
constexpr u32 kText_invalid_option_s = game::exe::var::text::invalid_option_s;   // "invalid option '%s'"
constexpr u32 kText_open = game::exe::var::text::open;   // "open"
constexpr u32 kText_rb = game::exe::var::text::rb;   // "rb"
constexpr u32 kText_read = game::exe::var::text::read;   // "read"
constexpr u32 kText_reopen = game::exe::var::text::reopen;   // "reopen"
constexpr u32 kText_s = game::exe::var::rdata::rdata_D58184;   // "@%s"
constexpr u32 kText_stdin = game::exe::var::text::stdin_;   // "=stdin"
namespace exe {
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::fn_A673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67430(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67430, game::exe::fn::other::fn_A67430, self, edx_); }
inline s32 lua_insert(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67470, game::exe::fn::other::lua_insert, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A675A0, game::exe::fn::other::fn_A675A0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67810, game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline u32 lua_objlen(Word self, Word edx_) { return callRegistersVia<u32>(k3_00A67880, game::exe::fn::other::lua_objlen, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67A10, game::exe::fn::other::fn_A67A10, self, edx_, {a1}); }
inline s32 function_A67AF0(Word a1, Word a2) { return callVia<s32>(k3_00A67AF0, game::exe::fn::other::fn_A67AF0, 0, {a1, a2}); }
inline s32 function_A681F0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A681F0, game::exe::fn::other::fn_A681F0, self, edx_, {a1, a2}); }
inline s32 function_A683D0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A683D0, game::exe::fn::other::fn_A683D0, self, edx_); }
inline s32 stack_init(Word esi_, Word edi_) { return callWith<s32>(game::exe::fn::app::stack_init, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 luaD_seterrorobj(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A68AF0, game::exe::fn::script::luaD_seterrorobj, self, edx_, {a1}); }
inline s32 luaD_reallocstack(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68C70, game::exe::fn::script::luaD_reallocstack, self, edx_); }
inline s32 luaD_reallocCI(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68CD0, game::exe::fn::script::luaD_reallocCI, self, edx_); }
inline s32 luaD_pcall(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00A696F0, game::exe::fn::script::luaD_pcall, self, edx_, {a1, a2, a3}); }
inline s32 adjuststack(Word a1) { return callVia<s32>(k3_00A69B80, game::exe::fn::other::adjuststack, 0, {a1}); }
inline s32 errfile(Word esi_, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::errfile, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 function_A6A290(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6A290, game::exe::fn::other::fn_A6A290, self, edx_, {a1}); }
inline Object_16* function_A6A4E0(Word self, Word edx_, Word a1) { return callRegistersVia<Object_16*>(k3_00A6A4E0, game::exe::fn::other::fn_A6A4E0, self, edx_, {a1}); }
inline s32 GCTM(Word esi_) { return callWith<s32>(game::exe::fn::other::GCTM, {{&Cpu::esi, esi_}}, {}); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegistersVia<u8>(k3_00A6D020, game::exe::fn::script::fn_A6D020, self, edx_, {a1}); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6FD10, game::exe::fn::script::fn_A6FD10, self, edx_, {a1}); }
inline s32 luaF_close(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A70070, game::exe::fn::script::luaF_close, self, edx_); }
inline s32 DumpString(Word eax_, Word esi_) { return callWith<s32>(game::exe::fn::other::DumpString, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
inline s32 DumpConstants(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::DumpConstants, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 DumpDebug(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::DumpDebug, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 DumpFunction(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A70820, game::exe::fn::other::DumpFunction, self, edx_, {a1}); }
inline Object_2* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline s32 luaU_header(Word self) { return callVia<s32>(k3_00A759A0, game::exe::fn::script::luaU_header, self); }
inline s32 SoundStream_DrawDebug(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A869B0, game::exe::fn::render::BSP_SoundStream_DrawDebug, self, {a1, a2}); }
inline s32 GameAllocator_Allocate(Word a1) { return callVia<s32>(k3_00BD1780, game::exe::fn::other::BSP_GameAllocator_Allocate, 0, {a1}); }
inline s32 GameAllocator_Release(Word a1, Word a2) { return callVia<s32>(k3_00BD17A0, game::exe::fn::other::BSP_GameAllocator_Release, 0, {a1, a2}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline s32 function_BFC72E(Word a1) { return call<s32>(game::exe::fn::other::fn_BFC72E, 0, {a1}); }
inline s32 function_BFCC1B(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BFCC1B, 0, {a1, a2}); }
inline s32 function_BFE3F8() { return call<s32>(game::exe::fn::other::fn_BFE3F8, 0); }
inline s32 function_BFFA8A(Word a1) { return callVia<s32>(k3_00BFFA8A, game::exe::fn::other::fn_BFFA8A, 0, {a1}); }
inline s32* unmatched() { return call<s32*>(game::exe::fn::other::LIBCRT_unmatched_00bffb8b, 0); }
inline s32 function_C0315D(Word a1) { return call<s32>(game::exe::fn::other::fn_C0315D, 0, {a1}); }
}
}
