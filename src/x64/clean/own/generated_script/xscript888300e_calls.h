// xscript888300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript888300e_types.h"

namespace game::xscript888300e {
constexpr u32 kTable_MissionLuaHost = 0xD0E7A8;   // table of functions
namespace exe {
inline s32 LuaObject_Construct(Word self) { return call<s32>(0xB65F50, self); }
inline bool LuaObject_EqualsCString(Word self, Word a1) { return call<bool>(0xB660F0, self, {a1}); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return call<u8>(0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return call<s32>(0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 MissionLuaCallQueue_Clear(Word self) { return call<s32>(0x887D90, self); }
}
}
