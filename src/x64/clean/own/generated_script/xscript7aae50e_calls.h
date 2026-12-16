// xscript7aae50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript7aae50e_types.h"

namespace game::xscript7aae50e {

namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(game::exe::fn::lua::byName, self, {a1, a2}); }
}
}
