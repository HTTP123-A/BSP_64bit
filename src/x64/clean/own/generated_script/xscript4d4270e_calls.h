// xscript4d4270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript4d4270e_types.h"

namespace game::xscript4d4270e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_FE_unitlib_nounlock = game::exe::var::text::FE_unitlib_nounlock;   // "FE.unitlib_nounlock"
constexpr u32 kText_HeavyCruiser = game::exe::var::text::HeavyCruiser;   // "HeavyCruiser"
constexpr u32 kText_LVLAA = game::exe::var::text::LVLAA;   // "LVLAA"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_UnlockDLCMinimum = game::exe::var::text::UnlockDLCMinimum;   // "UnlockDLCMinimum"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_9>& g_E188D8 = global<Ref<Object_9>>(game::exe::var::playerObject);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_IsBoolean(Word self) { return callVia<u8>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline char* LuaObject_Assign(Word self, Word a1) { return callVia<char*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<char*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<String*>(game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline ReferencePointerRange* function_4B8960(Word self) { return callVia<ReferencePointerRange*>(k3_004B8960, game::exe::fn::other::fn_4B8960, self); }
inline s32 TMPL_RefPtrRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C32E0, game::exe::fn::other::TMPL_RefPtrRange_Fill, 0, {a1, a2, a3}); }
inline ReferencePointerRange* function_4C94E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<ReferencePointerRange*>(k3_004C94E0, game::exe::fn::ships::fn_4C94E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4CC5A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC5A0, game::exe::fn::script::fn_4CC5A0, 0, {a1, a2, a3}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, game::exe::fn::other::BSP_ReferencePointerRange_Release, self, edx_, {a1, a2}); }
inline ReferencePointerRange* function_4CED80(Word self, Word a1, Word a2, Word a3) { return callVia<ReferencePointerRange*>(k3_004CED80, game::exe::fn::other::fn_4CED80, self, {a1, a2, a3}); }
inline s32 function_4CF5B0() { return callVia<s32>(k3_004CF5B0, game::exe::fn::ships::fn_4CF5B0, 0); }
inline ReferencePointerRange* function_4D2810(Word self, Word a1, Word a2, Word a3) { return callVia<ReferencePointerRange*>(k3_004D2810, game::exe::fn::other::fn_4D2810, self, {a1, a2, a3}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
}
}
