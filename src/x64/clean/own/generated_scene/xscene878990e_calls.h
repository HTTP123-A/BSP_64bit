// xscene878990e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene878990e_types.h"

namespace game::xscene878990e {
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_UnitTickableEntity = 0xD0DF70;   // table of functions
constexpr u32 kTable_UnitTickableEntity_ = 0xD0DF54;   // table of functions
constexpr u32 kTable_UnitTickableEntity__ = 0xD0DF4C;   // table of functions
constexpr u32 kTable_UnitTickableEntity___ = 0xD0DF48;   // table of functions
constexpr u32 kTable_UnitTickableEntity____ = 0xD0DF40;   // table of functions
constexpr u32 kTable_UnitTickableEntity_____ = 0xD0DF28;   // table of functions
constexpr u32 kText_damage = 0xCFD7C8;   // "damage"
constexpr u32 kText_damagedGFXLevel = 0xD0DEE8;   // "damagedGFXLevel"
constexpr u32 kText_enemy = 0xD0DF08;   // "_enemy"
constexpr u32 kText_fire = 0xCE6798;   // "fire"
constexpr u32 kText_fragile = 0xD0DEF8;   // "_fragile"
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return call<bool>(0xBDF4C0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4425C0, self, {a1, a2, a3, a4, a5}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 Resource_LoadWithGameFactory(Word self) { return callVia<s32>(k3_007188A0, 0x7188A0, self); }
inline s32 DecalList_AddDecal(Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x7407C0, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 UnitInstance_OnKilledLua(Word self) { return callVia<s32>(k3_0077D270, 0x77D270, self); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return call<s32>(0x77E380, self); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return call<s32>(0x77EED0, self, {a1}); }
inline s32 NetEntity_ReadReplicationState(Word self) { return call<s32>(0x77FAD0, self); }
inline s32 UnitTickElement_Destruct(Word self) { return call<s32>(0x875490, self); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, 0x875890, self, {a1, a2}); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return call<s32>(0x876EC0, self, {a1}); }
inline s32 STL_DamageableFrameTree_Advance(Word self) { return call<s32>(0x8772B0, self); }
inline s32 UnitTickableEntity_SetSceneNodesVisible(Word self, Word a1) { return callVia<s32>(k3_008781F0, 0x8781F0, self, {a1}); }
inline s32 DamageableClass_LoadModelResource(Word self, Word ebx_, Word a1) { return callWith<s32>(0x879590, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, 0x87AB30, self, edx_, {a1, a2}); }
inline s32 function_87B840(Word self, Word a1) { return call<s32>(0x87B840, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
}
}
