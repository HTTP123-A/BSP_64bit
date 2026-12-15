// xscript928920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript928920e_types.h"

namespace game::xscript928920e {
constexpr u32 kTable_LuaBinding = 0xD11138;   // table of functions
constexpr u32 kTable_LuaBinding_ = 0xD11120;   // table of functions
constexpr u32 kTable_LuaBinding__ = 0xD11118;   // table of functions
constexpr u32 kTable_LuaBinding___ = 0xD11114;   // table of functions
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_SetNil(Word self, Word a1) { return call<s32>(0xB67350, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
