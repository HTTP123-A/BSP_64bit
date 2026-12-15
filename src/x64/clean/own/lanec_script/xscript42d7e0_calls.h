// xscript42d7e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript42d7e0_types.h"

namespace game::xscript42d7e0 {
constexpr u32 kImport_D3DXFloat16To32Array = 0xCE23E4;   // import
constexpr u32 kText__14g = 0xD57A18;   // "%.14g"
constexpr u32 kText_stack_overflow = 0xD58104;   // "stack overflow"
namespace exe {
inline s32 correctstack(Word self, Word edx_) { return callRegisters<s32>(0xA68BE0, self, edx_); }
inline s32 luaD_reallocstack(Word self, Word edx_) { return callRegisters<s32>(0xA68C70, self, edx_); }
inline s32 luaD_reallocCI(Word self, Word edx_) { return callRegisters<s32>(0xA68CD0, self, edx_); }
inline s32 luaD_growstack(Word self, Word edx_) { return callRegisters<s32>(0xA68D50, self, edx_); }
inline s32 luaD_callhook(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68D70, self, edx_, {a1}); }
inline s32 adjust_varargs(Word self, Word esi_, Word a1) { return callWith<s32>(0xA68E40, {{&Cpu::ecx, self}, {&Cpu::esi, esi_}}, {a1}); }
inline Object_9* tryfuncTM(Word esi_, Word edi_) { return callWith<Object_9*>(0xA68F80, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 luaD_poscall(Word self, Word edx_) { return callRegisters<s32>(0xA69080, self, edx_); }
inline s32 resetstack(Word esi_, Word a1) { return callWith<s32>(0xA692B0, {{&Cpu::esi, esi_}}, {a1}); }
inline Object_5* function_A69370(Word esi_) { return callWith<Object_5*>(0xA69370, {{&Cpu::esi, esi_}}, {}); }
inline s32 function_A69580(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA69580, self, edx_, {a1}); }
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(0xA6B6D0, 0, {a1, a2}); }
inline s32 luaO_str2d(Word self, Word edx_) { return callRegisters<s32>(0xA6BB20, self, edx_); }
inline s32 reallymarkobject(Word self, Word edx_) { return callRegisters<s32>(0xA6C0F0, self, edx_); }
inline s32 luaC_separateudata(Word self, Word edx_) { return callRegisters<s32>(0xA6C1F0, self, edx_); }
inline s32 propagatemark(Word eax_) { return callWith<s32>(0xA6C720, {{&Cpu::eax, eax_}}, {}); }
inline s32 cleartable(Word eax_) { return callWith<s32>(0xA6C870, {{&Cpu::eax, eax_}}, {}); }
inline s32* sweeplist(Word self, Word edx_, Word a1) { return callRegisters<s32*>(0xA6C9D0, self, edx_, {a1}); }
inline s32 checkSizes(Word ebx_) { return callWith<s32>(0xA6CA60, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 GCTM(Word esi_) { return callWith<s32>(0xA6CAD0, {{&Cpu::esi, esi_}}, {}); }
inline s32 markmt(Word ebx_) { return callWith<s32>(0xA6CC00, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 markroot(Word ebx_, Word edi_) { return callWith<s32>(0xA6CC30, {{&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 remarkupvals(Word edi_) { return callWith<s32>(0xA6CCA0, {{&Cpu::edi, edi_}}, {}); }
inline s32 atomic(Word eax_, Word ebx_) { return callWith<s32>(0xA6CCE0, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 singlestep(Word eax_) { return callWith<s32>(0xA6CDE0, {{&Cpu::eax, eax_}}, {}); }
inline Object_29* luaH_getstr(Word self, Word edx_) { return callRegisters<Object_29*>(0xA6F4F0, self, edx_); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6FD10, self, edx_, {a1}); }
inline s32 luaM_toobig(Word self) { return call<s32>(0xA709F0, self); }
inline s32 luaM_realloc(Word self, Word a1, Word a2) { return call<s32>(0xA70A10, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BFBDBB(Word a1) { return call<s32>(0xBFBDBB, 0, {a1}); }
inline s32 function_C03570(Word a1, Word a2) { return call<s32>(0xC03570, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
}
}
