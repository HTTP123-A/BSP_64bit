// xships4aec00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4aec00e_types.h"

namespace game::xships4aec00e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_DiagnosticSink = 0xCE752C;   // table of functions
constexpr u32 kTable_SoldierClass = 0xCE7150;   // table of functions
constexpr u32 kTable_SoldierRegistry = 0xCE7160;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_ShipPartClass = 0xCE6F70;   // "ShipPartClass"
inline s32& g_E187F0 = global<s32>(0xE187F0);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<s32>& g_109CF14 = global<Ref<s32>>(0x109CF14);
namespace exe {
inline Ref<Object_3>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<Object_3>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline Object_10* STL_StringFloatMap_AllocateBlankNode() { return call<Object_10*>(0x443E20, 0); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
inline Object_3* ShipPartClass_Construct(Word self) { return callVia<Object_3*>(k3_004AC910, 0x4AC910, self); }
inline Ref<Object_3>* function_4AE7F0(Word self, Word a1) { return call<Ref<Object_3>*>(0x4AE7F0, self, {a1}); }
inline s32 ShipPartClassRegistry_GetSingleton(Word self) { return call<s32>(0x4AEB30, self); }
inline Object_7* STL_SoldierRegistry_AllocateBlankNode() { return call<Object_7*>(0x4AFED0, 0); }
inline s32 STL_SoldierRegistry_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4B09A0, self, {a1, a2, a3, a4, a5}); }
inline s32 TMPL_RefPtrRange_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C3430, 0x4C3430, 0, {a1, a2, a3}); }
}
}
