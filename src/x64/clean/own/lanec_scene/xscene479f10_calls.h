// xscene479f10_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene479f10_types.h"

namespace game::xscene479f10 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Record54_CopyAssign(Word self, Word a1) { return call<s32>(0x47F930, self, {a1}); }
inline Record4C* Record4C_CopyAssign(Word self, Word a1) { return call<Record4C*>(0x47F9C0, self, {a1}); }
inline s32 STL_Pod18Range_Copy(Word a1, Word a2, Word a3) { return call<s32>(0x47FC30, 0, {a1, a2, a3}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x487380, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
