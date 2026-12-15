// xscript4155b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript4155b0_types.h"

namespace game::xscript4155b0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_call = 0xD56F5C;   // "call"
namespace exe {
inline Object_2* callrethooks(Word eax_, Word esi_) { return callWith<Object_2*>(0xA69020, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
inline s32 function_A69330(Word self, Word edx_) { return callRegisters<s32>(0xA69330, self, edx_); }
inline s32 function_A69580(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA69580, self, edx_, {a1}); }
inline s32 function_A6B900(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6B900, self, edx_, {a1}); }
inline s32 reallymarkobject(Word self, Word edx_) { return callRegisters<s32>(0xA6C0F0, self, edx_); }
inline s32 freeobj(Word self, Word edx_) { return callRegisters<s32>(0xA6C960, self, edx_); }
inline Object_40* sweeplist(Word self, Word edx_, Word a1) { return callRegisters<Object_40*>(0xA6C9D0, self, edx_, {a1}); }
inline s32 function_A6CEE0(Word self) { return call<s32>(0xA6CEE0, self); }
inline Object_26* luaT_gettm(Word self, Word edx_, Word a1) { return callRegisters<Object_26*>(0xA6D100, self, edx_, {a1}); }
inline Object_7* luaT_gettmbyobj(Word self, Word edx_, Word a1) { return callRegisters<Object_7*>(0xA6D130, self, edx_, {a1}); }
inline s32 function_A6F380(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6F380, self, edx_, {a1}); }
inline Object_18* luaH_getstr(Word self, Word edx_) { return callRegisters<Object_18*>(0xA6F4F0, self, edx_); }
inline Object_17* luaH_setnum(Word self, Word edx_, Word a1) { return callRegisters<Object_17*>(0xA6F640, self, edx_, {a1}); }
inline Object_18* newkey(Word self, Word edx_, Word a1) { return callRegisters<Object_18*>(0xA6FA60, self, edx_, {a1}); }
inline Object_18* luaH_setstr(Word self, Word edx_, Word a1) { return callRegisters<Object_18*>(0xA6FB70, self, edx_, {a1}); }
inline s32 function_A6FBB0(Word self, Word edx_) { return callRegisters<s32>(0xA6FBB0, self, edx_); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6FD10, self, edx_, {a1}); }
inline s32 luaF_close(Word self, Word edx_) { return callRegisters<s32>(0xA70070, self, edx_); }
inline Object_9* luaM_toobig(Word self) { return call<Object_9*>(0xA709F0, self); }
inline Object_9* luaM_realloc(Word self, Word a1, Word a2) { return call<Object_9*>(0xA70A10, self, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
}
}
