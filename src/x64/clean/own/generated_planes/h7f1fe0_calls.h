#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7f1fe0_types.h"

namespace game::h7f1fe0 {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D086F4;   // table of functions
constexpr u32 kText_FireStance = game::exe::var::text::FireStance;   // "FireStance"
constexpr u32 kText_PlayerCommandsEnabled = game::exe::var::text::PlayerCommandsEnabled;   // "PlayerCommandsEnabled"
constexpr u32 kText_ReloadEnabled = game::exe::var::text::ReloadEnabled;   // "ReloadEnabled"
namespace exe {
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline s32 CommandControllerStateMessage_Build(Word self, Word a1) { return callVia<s32>(k3_00721280, game::exe::fn::director::buildBase, self, {a1}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, game::exe::fn::unitOwnerEntity::activateAndRegister, self); }
inline s32 PlaneSquadron_SetHomeAirBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_007F1C00, game::exe::fn::planeSquadron::setHomeAirBase, self, {a1, a2}); }
inline s32 PlaneSquadron_SelectAvoidZoneLayers(Word self, Word a1, Word a2) { return callVia<s32>(k3_007F1D90, game::exe::fn::planes::BSP_PlaneSquadron_SelectAvoidZoneLayers, self, {a1, a2}); }
inline Object_7* PlaneSquadronCommandBlock_Construct(Word self, Word a1) { return callVia<Object_7*>(k3_0084D810, game::exe::fn::planes::BSP_PlaneSquadronCommandBlock_Construct, self, {a1}); }
inline Object_10* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_10*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, game::exe::fn::other::BSP_PropertyBag_GetSkill, self); }
inline s32 Unit_BindLuaClass(Word self, Word a1, Word a2) { return callVia<s32>(k3_009292B0, game::exe::fn::unit::bindLuaClass, self, {a1, a2}); }
}
}
