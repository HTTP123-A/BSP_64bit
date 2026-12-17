// xscript4155b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript4155b0_types.h"

namespace game::xscript4155b0 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_call = game::exe::var::text::call;   // "call"
namespace exe {
inline Object_2* callrethooks(Word eax_, Word esi_) { return callWith<Object_2*>(game::exe::fn::other::callrethooks, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {}); }
inline s32 function_A69330(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A69330, game::exe::fn::other::fn_A69330, self, edx_); }
inline s32 function_A69580(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A69580, game::exe::fn::script::fn_A69580, self, edx_, {a1}); }
inline s32 function_A6B900(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6B900, game::exe::fn::script::fn_A6B900, self, edx_, {a1}); }
inline s32 reallymarkobject(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6C0F0, game::exe::fn::other::reallymarkobject, self, edx_); }
inline s32 freeobj(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::freeobj, self, edx_); }
inline Object_40* sweeplist(Word self, Word edx_, Word a1) { return callRegistersVia<Object_40*>(k3_00A6C9D0, game::exe::fn::other::sweeplist, self, edx_, {a1}); }
inline s32 function_A6CEE0(Word self) { return callVia<s32>(k3_00A6CEE0, game::exe::fn::script::fn_A6CEE0, self); }
inline Object_26* luaT_gettm(Word self, Word edx_, Word a1) { return callRegistersVia<Object_26*>(k3_00A6D100, game::exe::fn::script::luaT_gettm, self, edx_, {a1}); }
inline Object_7* luaT_gettmbyobj(Word self, Word edx_, Word a1) { return callRegistersVia<Object_7*>(k3_00A6D130, game::exe::fn::script::luaT_gettmbyobj, self, edx_, {a1}); }
inline s32 function_A6F380(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6F380, game::exe::fn::script::fn_A6F380, self, edx_, {a1}); }
inline Object_18* luaH_getstr(Word self, Word edx_) { return callRegistersVia<Object_18*>(k3_00A6F4F0, game::exe::fn::script::luaH_getstr, self, edx_); }
inline Object_17* luaH_setnum(Word self, Word edx_, Word a1) { return callRegistersVia<Object_17*>(k3_00A6F640, game::exe::fn::script::luaH_setnum, self, edx_, {a1}); }
inline Object_18* newkey(Word self, Word edx_, Word a1) { return callRegistersVia<Object_18*>(k3_00A6FA60, game::exe::fn::other::newkey, self, edx_, {a1}); }
inline Object_18* luaH_setstr(Word self, Word edx_, Word a1) { return callRegistersVia<Object_18*>(k3_00A6FB70, game::exe::fn::script::luaH_setstr, self, edx_, {a1}); }
inline s32 function_A6FBB0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6FBB0, game::exe::fn::script::fn_A6FBB0, self, edx_); }
inline s32 function_A6FD10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6FD10, game::exe::fn::script::fn_A6FD10, self, edx_, {a1}); }
inline s32 luaF_close(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A70070, game::exe::fn::script::luaF_close, self, edx_); }
inline Object_9* luaM_toobig(Word self) { return callVia<Object_9*>(k3_00A709F0, game::exe::fn::script::luaM_toobig, self); }
inline Object_9* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
}
}
