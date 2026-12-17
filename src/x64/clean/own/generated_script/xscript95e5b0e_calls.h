// xscript95e5b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript95e5b0e_types.h"

namespace game::xscript95e5b0e {
constexpr u32 kText_DummyObjectID = game::exe::var::text::DummyObjectID;   // "DummyObjectID"
constexpr u32 kText_LaunchClassID = game::exe::var::text::LaunchClassID;   // "LaunchClassID"
constexpr u32 kText_LaunchEquipment = game::exe::var::text::LaunchEquipment;   // "LaunchEquipment"
constexpr u32 kText_botLevelHandler = game::exe::var::text::botLevelHandler;   // "_botLevelHandler"
constexpr u32 kText_enablePlayerSteer = game::exe::var::text::enablePlayerSteer;   // "enablePlayerSteer"
constexpr u32 kText_exitTimer = game::exe::var::text::exitTimer;   // "exitTimer"
constexpr u32 kText_fireState = game::exe::var::text::fireState;   // "fireState"
constexpr u32 kText_lastFireTime = game::exe::var::text::lastFireTime;   // "lastFireTime"
constexpr u32 kText_lastSmokeTime = game::exe::var::text::lastSmokeTime;   // "lastSmokeTime"
constexpr u32 kText_torpedoDeviation = game::exe::var::text::torpedoDeviation;   // "torpedoDeviation"
constexpr u32 kText_vehicle = game::exe::var::text::vehicle_D1A930;   // "_vehicle"
constexpr u32 kText_weaponDirector = game::exe::var::text::weaponDirector;   // "weaponDirector"
inline u8& g_F87152 = global<u8>(game::exe::var::showsAll);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 SkillLevel_Read(Word self, Word a1) { return callVia<s32>(k3_006E6360, game::exe::fn::other::BSP_SkillLevel_Read, self, {a1}); }
inline Object_8* UnitGunneryAi_Construct(Word self) { return callVia<Object_8*>(k3_00864580, game::exe::fn::units::gunners, self); }
inline s32 UnitTickableEntity_SEntityInitSlotA4(Word self) { return callVia<s32>(k3_0087BF80, game::exe::fn::app::BSP_UnitTickableEntity_SEntityInitSlotA4, self); }
inline Object_9* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_9*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 unit_gather_gun_ranges(Word self) { return callVia<s32>(k3_00953B80, game::exe::fn::weapons::unit_gather_gun_ranges_00953b80, self); }
inline s32 Unit_RebuildWeaponCategoryIndex(Word self) { return callVia<s32>(k3_00956C20, game::exe::fn::gun::listWeaponsAgain, self); }
inline s32 Unit_AttachFlagNode(Word self) { return callVia<s32>(k3_0095DE00, game::exe::fn::other::BSP_Unit_AttachFlagNode, self); }
}
}
