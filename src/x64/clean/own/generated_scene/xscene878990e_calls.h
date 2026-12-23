// xscene878990e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene878990e_types.h"

namespace game::xscene878990e {
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_UnitTickableEntity = game::exe::var::rdata::rdata_D0DF70;   // table of functions
constexpr u32 kTable_UnitTickableEntity_ = game::exe::var::rdata::rdata_D0DF54;   // table of functions
constexpr u32 kTable_UnitTickableEntity__ = game::exe::var::rdata::rdata_D0DF4C;   // table of functions
constexpr u32 kTable_UnitTickableEntity___ = game::exe::var::rdata::rdata_D0DF48;   // table of functions
constexpr u32 kTable_UnitTickableEntity____ = game::exe::var::rdata::rdata_D0DF40;   // table of functions
constexpr u32 kTable_UnitTickableEntity_____ = game::exe::var::rdata::rdata_D0DF28;   // table of functions
constexpr u32 kText_damage = game::exe::var::text::damage;   // "damage"
constexpr u32 kText_damagedGFXLevel = game::exe::var::text::damagedGFXLevel;   // "damagedGFXLevel"
constexpr u32 kText_enemy = game::exe::var::text::enemy;   // "_enemy"
constexpr u32 kText_fire = game::exe::var::text::fire;   // "fire"
constexpr u32 kText_fragile = game::exe::var::text::fragile;   // "_fragile"
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return callVia<bool>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004425C0, game::exe::fn::script::BSP_LuaReader_Construct, self, {a1, a2, a3, a4, a5}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 Resource_LoadWithGameFactory(Word self) { return callVia<s32>(k3_007188A0, game::exe::fn::effect::load, self); }
inline s32 DecalList_AddDecal(Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::effects::BSP_DecalList_AddDecal, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 UnitInstance_OnKilledLua(Word self) { return callVia<s32>(k3_0077D270, game::exe::fn::planes::onKilledInScript, self); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return callVia<s32>(k3_0077E380, game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, self); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0077EED0, game::exe::fn::ordnance::construct, self, {a1}); }
inline s32 NetEntity_ReadReplicationState(Word self) { return callVia<s32>(k3_0077FAD0, game::exe::fn::entity::readState, self); }
inline s32 UnitTickElement_Destruct(Word self) { return callVia<s32>(k3_00875490, game::exe::fn::other::BSP_UnitTickElement_Destruct, self); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, game::exe::fn::step::construct, self, {a1, a2}); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return callVia<s32>(k3_00876EC0, game::exe::fn::unit::setLook, self, {a1}); }
inline s32 STL_DamageableFrameTree_Advance(Word self) { return callVia<s32>(k3_008772B0, game::exe::fn::app::STL_DamageableFrameTree_Advance_008772b0, self); }
inline s32 UnitTickableEntity_SetSceneNodesVisible(Word self, Word a1) { return callVia<s32>(k3_008781F0, game::exe::fn::gun::showParts, self, {a1}); }
inline s32 DamageableClass_LoadModelResource(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::gunClass::loadModel, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 DamageableClass_ReleaseOwnerRows(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0087AB30, game::exe::fn::other::BSP_DamageableClass_ReleaseOwnerRows, self, edx_, {a1, a2}); }
inline s32 function_87B840(Word self, Word a1) { return callVia<s32>(k3_0087B840, game::exe::fn::other::fn_87B840, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
}
}
