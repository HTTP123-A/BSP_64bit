// xships475710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships475710e_types.h"

namespace game::xships475710e {
constexpr u32 kText_BuoyClass = game::exe::var::text::BuoyClass;   // "BuoyClass"
constexpr u32 kText__0AG = game::exe::var::text::n0AG;   // "0AG"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 function_474420(Word self) { return callVia<s32>(k3_00474420, game::exe::fn::other::fn_474420, self); }
inline s32 function_474CF0(Word self, Word a1) { return callVia<s32>(k3_00474CF0, game::exe::fn::other::fn_474CF0, self, {a1}); }
inline Ref<NamedClassBase>* BuoyClassRegistry_Index(Word self, Word a1) { return callVia<Ref<NamedClassBase>*>(k3_004753A0, game::exe::fn::other::BSP_BuoyClassRegistry_Index, self, {a1}); }
inline Object_5* BuoyClassRegistry_GetSingleton(Word self) { return callVia<Object_5*>(k3_00475640, game::exe::fn::app::BSP_BuoyClassRegistry_GetSingleton, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
}
}
