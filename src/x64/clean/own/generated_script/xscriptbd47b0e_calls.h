// xscriptbd47b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptbd47b0e_types.h"

namespace game::xscriptbd47b0e {
constexpr u32 kTable_LuaStateOwner = game::exe::var::rdata::rdata_D682F0;   // table of functions
namespace exe {
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SingletonLifetimeClient_Construct(Word self) { return callVia<s32>(k3_00BD3810, game::exe::fn::app::BSP_SingletonLifetimeClient_Construct, self); }
inline s32 LuaObjectVector_PopBack(Word self) { return callVia<s32>(k3_00BD7130, game::exe::fn::script::BSP_LuaObjectVector_PopBack, self); }
inline s32 LuaObject_SetTypedValue(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD7180, game::exe::fn::script::BSP_LuaObject_SetTypedValue, self, {a1, a2, a3, a4}); }
}
}
