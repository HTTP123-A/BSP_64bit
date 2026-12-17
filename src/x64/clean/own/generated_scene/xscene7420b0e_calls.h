// xscene7420b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7420b0e_types.h"

namespace game::xscene7420b0e {
constexpr u32 kText_Mv = game::exe::var::text::Mv;   // " Mv"
constexpr u32 kText_Path = game::exe::var::text::Path;   // "Path"
constexpr u32 kText_kemeny = game::exe::var::text::kemeny;   // "kemeny"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_27>& g_E19A70 = global<Ref<Object_27>>(game::exe::var::data::data_E19A70);
namespace exe {
inline s32 function_A4D610(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_A4D610, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00467050, game::exe::fn::matrix::setRotationFromEuler, self, {a1, a2, a3}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline Vec3* TargetDescriptor_ResolvePosition(Word self, Word a1) { return callVia<Vec3*>(k3_006F7DD0, game::exe::fn::orderTarget::position, self, {a1}); }
inline Object_18* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline Object_14* EntityOrderMessage_CommandFromOrdinal(Word self) { return callVia<Object_14*>(k3_0077A050, game::exe::fn::planes::orderOfMessage, self); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, game::exe::fn::unitOwnerEntity::activateAndRegister, self); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, game::exe::fn::entity::pathOf, self); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, game::exe::fn::weaponDirector::setFireTarget, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline Entity* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Entity*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline Object_3* PropertyBag_GetSkill(Word self) { return callVia<Object_3*>(k3_00927A80, game::exe::fn::other::BSP_PropertyBag_GetSkill, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 VehicleClass_BindModelData(Word self) { return callVia<s32>(k3_0095F500, game::exe::fn::models::BSP_VehicleClass_BindModelData, self); }
}
}
