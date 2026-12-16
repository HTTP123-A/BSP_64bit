// xscripta68870_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta68870_types.h"

namespace game::xscripta68870 {
constexpr u32 kFunction_f_parser = 0xA691A0;
constexpr u32 kFunction_getF = 0xA69EA0;
constexpr u32 kText_cannot_s_s_s = 0xD58170;   // "cannot %s %s: %s"
constexpr u32 kText_invalid_option_s = 0xD58278;   // "invalid option '%s'"
constexpr u32 kText_open = 0xD05210;   // "open"
constexpr u32 kText_rb = 0xCE786C;   // "rb"
constexpr u32 kText_read = 0xD5782C;   // "read"
constexpr u32 kText_reopen = 0xD58188;   // "reopen"
constexpr u32 kText_s = 0xD58184;   // "@%s"
constexpr u32 kText_stdin = 0xD58190;   // "=stdin"
namespace exe {
inline s32 function_A673D0(Word self) { return call<s32>(0xA673D0, self); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A67430(Word self, Word edx_) { return callRegisters<s32>(0xA67430, self, edx_); }
inline s32 lua_insert(Word self, Word edx_) { return callRegisters<s32>(0xA67470, self, edx_); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67810, self, edx_, {a1}); }
inline u32 lua_objlen(Word self, Word edx_) { return callRegisters<u32>(0xA67880, self, edx_); }
inline s32 function_A67A10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67A10, self, edx_, {a1}); }
inline s32 function_A67AF0(Word a1, Word a2) { return call<s32>(0xA67AF0, 0, {a1, a2}); }
inline s32 function_A681F0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xA681F0, self, edx_, {a1, a2}); }
inline s32 function_A683D0(Word self, Word edx_) { return callRegisters<s32>(0xA683D0, self, edx_); }
inline s32 stack_init(Word esi_, Word edi_) { return callWith<s32>(0xA68670, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 luaD_seterrorobj(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68AF0, self, edx_, {a1}); }
inline s32 luaD_reallocstack(Word self, Word edx_) { return callRegisters<s32>(0xA68C70, self, edx_); }
inline s32 luaD_reallocCI(Word self, Word edx_) { return callRegisters<s32>(0xA68CD0, self, edx_); }
inline s32 luaD_pcall(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xA696F0, self, edx_, {a1, a2, a3}); }
inline s32 adjuststack(Word a1) { return call<s32>(0xA69B80, 0, {a1}); }
inline s32 errfile(Word esi_, Word edi_, Word a1) { return callWith<s32>(0xA69F10, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 function_A6A290(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6A290, self, edx_, {a1}); }
inline Object_16* function_A6A4E0(Word self, Word edx_, Word a1) { return callRegisters<Object_16*>(0xA6A4E0, self, edx_, {a1}); }
inline s32 GCTM(Word esi_) { return callWith<s32>(0xA6CAD0, {{&Cpu::esi, esi_}}, {}); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegisters<u8>(0xA6D020, self, edx_, {a1}); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6FD10, self, edx_, {a1}); }
inline s32 luaF_close(Word self, Word edx_) { return callRegisters<s32>(0xA70070, self, edx_); }
inline s32 DumpString(Word eax_, Word esi_) { return callWith<s32>(0xA70530, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
inline s32 DumpConstants(Word eax_, Word a1) { return callWith<s32>(0xA705B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 DumpDebug(Word eax_, Word a1) { return callWith<s32>(0xA706D0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 DumpFunction(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA70820, self, edx_, {a1}); }
inline Object_2* luaM_realloc(Word self, Word a1, Word a2) { return call<Object_2*>(0xA70A10, self, {a1, a2}); }
inline s32 luaU_header(Word self) { return call<s32>(0xA759A0, self); }
inline s32 SoundStream_DrawDebug(Word self, Word a1, Word a2) { return call<s32>(0xA869B0, self, {a1, a2}); }
inline s32 GameAllocator_Allocate(Word a1) { return call<s32>(0xBD1780, 0, {a1}); }
inline s32 GameAllocator_Release(Word a1, Word a2) { return callVia<s32>(k3_00BD17A0, 0xBD17A0, 0, {a1, a2}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline s32 function_BFC72E(Word a1) { return call<s32>(0xBFC72E, 0, {a1}); }
inline s32 function_BFCC1B(Word a1, Word a2) { return call<s32>(0xBFCC1B, 0, {a1, a2}); }
inline s32 function_BFE3F8() { return call<s32>(0xBFE3F8, 0); }
inline s32 function_BFFA8A(Word a1) { return call<s32>(0xBFFA8A, 0, {a1}); }
inline s32* unmatched() { return call<s32*>(0xBFFB8B, 0); }
inline s32 function_C0315D(Word a1) { return call<s32>(0xC0315D, 0, {a1}); }
}
}
