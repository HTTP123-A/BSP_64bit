// xscript42d7e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript42d7e0_types.h"

namespace game::xscript42d7e0 {
constexpr u32 kImport_D3DXFloat16To32Array = game::exe::var::import::d3dx9_40_D3DXFloat16To32Array;   // import
constexpr u32 kText__14g = game::exe::var::rdata::rdata_D57A18;   // "%.14g"
constexpr u32 kText_stack_overflow = game::exe::var::text::stack_overflow;   // "stack overflow"
namespace exe {
inline s32 correctstack(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68BE0, game::exe::fn::other::correctstack, self, edx_); }
inline s32 luaD_reallocstack(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68C70, game::exe::fn::script::luaD_reallocstack, self, edx_); }
inline s32 luaD_reallocCI(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A68CD0, game::exe::fn::script::luaD_reallocCI, self, edx_); }
inline s32 luaD_growstack(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::script::luaD_growstack, self, edx_); }
inline s32 luaD_callhook(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A68D70, game::exe::fn::script::luaD_callhook, self, edx_, {a1}); }
inline s32 adjust_varargs(Word self, Word esi_, Word a1) { return callWith<s32>(game::exe::fn::other::adjust_varargs, {{&Cpu::ecx, self}, {&Cpu::esi, esi_}}, {a1}); }
inline Object_9* tryfuncTM(Word esi_, Word edi_) { return callWith<Object_9*>(game::exe::fn::other::tryfuncTM, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 luaD_poscall(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A69080, game::exe::fn::script::luaD_poscall, self, edx_); }
inline s32 resetstack(Word esi_, Word a1) { return callWith<s32>(game::exe::fn::other::resetstack, {{&Cpu::esi, esi_}}, {a1}); }
inline Object_5* function_A69370(Word esi_) { return callWith<Object_5*>(game::exe::fn::script::fn_A69370, {{&Cpu::esi, esi_}}, {}); }
inline s32 function_A69580(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A69580, game::exe::fn::script::fn_A69580, self, edx_, {a1}); }
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(game::exe::fn::script::fn_A6B6D0, 0, {a1, a2}); }
inline s32 luaO_str2d(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6BB20, game::exe::fn::script::luaO_str2d, self, edx_); }
inline s32 reallymarkobject(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6C0F0, game::exe::fn::other::reallymarkobject, self, edx_); }
inline s32 luaC_separateudata(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6C1F0, game::exe::fn::script::luaC_separateudata, self, edx_); }
inline s32 propagatemark(Word eax_) { return callWith<s32>(game::exe::fn::other::propagatemark, {{&Cpu::eax, eax_}}, {}); }
inline s32 cleartable(Word eax_) { return callWith<s32>(game::exe::fn::other::cleartable, {{&Cpu::eax, eax_}}, {}); }
inline s32* sweeplist(Word self, Word edx_, Word a1) { return callRegistersVia<s32*>(k3_00A6C9D0, game::exe::fn::other::sweeplist, self, edx_, {a1}); }
inline s32 checkSizes(Word ebx_) { return callWith<s32>(game::exe::fn::other::checkSizes, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 GCTM(Word esi_) { return callWith<s32>(game::exe::fn::other::GCTM, {{&Cpu::esi, esi_}}, {}); }
inline s32 markmt(Word ebx_) { return callWith<s32>(game::exe::fn::other::markmt, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 markroot(Word ebx_, Word edi_) { return callWith<s32>(game::exe::fn::other::markroot, {{&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 remarkupvals(Word edi_) { return callWith<s32>(game::exe::fn::other::remarkupvals, {{&Cpu::edi, edi_}}, {}); }
inline s32 atomic(Word eax_, Word ebx_) { return callWith<s32>(game::exe::fn::other::atomic, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 singlestep(Word eax_) { return callWith<s32>(game::exe::fn::other::singlestep, {{&Cpu::eax, eax_}}, {}); }
inline Object_29* luaH_getstr(Word self, Word edx_) { return callRegistersVia<Object_29*>(k3_00A6F4F0, game::exe::fn::script::luaH_getstr, self, edx_); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6FD10, game::exe::fn::script::fn_A6FD10, self, edx_, {a1}); }
inline s32 luaM_toobig(Word self) { return callVia<s32>(k3_00A709F0, game::exe::fn::script::luaM_toobig, self); }
inline s32 luaM_realloc(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BFBDBB(Word a1) { return call<s32>(game::exe::fn::other::fn_BFBDBB, 0, {a1}); }
inline s32 function_C03570(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C03570, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
}
}
