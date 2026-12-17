// xships4aec00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4aec00e_types.h"

namespace game::xships4aec00e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_DiagnosticSink = game::exe::var::rdata::rdata_CE752C;   // table of functions
constexpr u32 kTable_SoldierClass = game::exe::vtable::SoldierClass;   // table of functions
constexpr u32 kTable_SoldierRegistry = game::exe::var::rdata::rdata_CE7160;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_ShipPartClass = game::exe::var::text::ShipPartClass;   // "ShipPartClass"
inline s32& g_E187F0 = global<s32>(game::exe::var::data::data_E187F0);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<s32>& g_109CF14 = global<Ref<s32>>(game::exe::var::data::data_109CF14);
namespace exe {
inline Ref<Object_3>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<Object_3>*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline Object_10* STL_StringFloatMap_AllocateBlankNode() { return callVia<Object_10*>(k3_00443E20, game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
inline Object_3* ShipPartClass_Construct(Word self) { return callVia<Object_3*>(k3_004AC910, game::exe::fn::ships::BSP_ShipPartClass_Construct, self); }
inline Ref<Object_3>* function_4AE7F0(Word self, Word a1) { return callVia<Ref<Object_3>*>(k3_004AE7F0, game::exe::fn::other::fn_4AE7F0, self, {a1}); }
inline s32 ShipPartClassRegistry_GetSingleton(Word self) { return callVia<s32>(k3_004AEB30, game::exe::fn::ships::BSP_ShipPartClassRegistry_GetSingleton, self); }
inline Object_7* STL_SoldierRegistry_AllocateBlankNode() { return callVia<Object_7*>(k3_004AFED0, game::exe::fn::other::STL_SoldierRegistry_AllocateBlankNode_004AFED0, 0); }
inline s32 STL_SoldierRegistry_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004B09A0, game::exe::fn::other::STL_SoldierRegistry_EraseRange_004B09A0, self, {a1, a2, a3, a4, a5}); }
inline s32 TMPL_RefPtrRange_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C3430, game::exe::fn::other::TMPL_RefPtrRange_Copy, 0, {a1, a2, a3}); }
}
}
