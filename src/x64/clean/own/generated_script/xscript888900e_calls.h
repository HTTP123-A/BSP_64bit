// xscript888900e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript888900e_types.h"

namespace game::xscript888900e {
constexpr u32 kText_Ptr = 0xCFAD08;   // "Ptr"
namespace exe {
inline bool LuaObject_IsLightUserdata(Word self) { return call<bool>(0xB66160, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline Object_2* LuaObject_ToUserdata(Word self) { return call<Object_2*>(0xB662D0, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
}
}
