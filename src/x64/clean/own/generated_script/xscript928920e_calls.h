// xscript928920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript928920e_types.h"

namespace game::xscript928920e {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding3;   // table of functions
constexpr u32 kTable_LuaBinding_ = game::exe::vtable::LuaBinding4;   // table of functions
constexpr u32 kTable_LuaBinding__ = game::exe::vtable::LuaBinding5;   // table of functions
constexpr u32 kTable_LuaBinding___ = game::exe::vtable::LuaBinding6;   // table of functions
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_SetNil(Word self, Word a1) { return callVia<s32>(k3_00B67350, game::exe::fn::mission::setNilAtName, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
