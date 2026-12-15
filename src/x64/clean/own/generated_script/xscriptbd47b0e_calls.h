// xscriptbd47b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscriptbd47b0e_types.h"

namespace game::xscriptbd47b0e {
constexpr u32 kTable_LuaStateOwner = 0xD682F0;   // table of functions
namespace exe {
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SingletonLifetimeClient_Construct(Word self) { return call<s32>(0xBD3810, self); }
inline s32 LuaObjectVector_PopBack(Word self) { return call<s32>(0xBD7130, self); }
inline s32 LuaObject_SetTypedValue(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD7180, self, {a1, a2, a3, a4}); }
}
}
