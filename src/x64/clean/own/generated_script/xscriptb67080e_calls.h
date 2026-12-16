// xscriptb67080e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscriptb67080e_types.h"

namespace game::xscriptb67080e {

namespace exe {
inline s32 lua_checkstack(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::lua_checkstack, self, edx_); }
inline s32 function_A673D0(Word self) { return call<s32>(game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A679C0(Word self) { return call<s32>(game::exe::fn::other::fn_A679C0, self); }
inline s32 lua_next(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::lua_next, self, edx_); }
inline s32 LuaStateOwner_ReleaseTrackedObject(Word self, Word esi_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::script::BSP_LuaStateOwner_ReleaseTrackedObject, {{&Cpu::ecx, self}, {&Cpu::esi, esi_}}, {a1, a2, a3}); }
inline s32 function_122F5E7(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x122F5E7, self, {a1, a2, a3}); }
}
}
