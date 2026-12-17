// xplanes6ceb70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6ceb70e_types.h"

namespace game::xplanes6ceb70e {
constexpr u32 kTable_AirField = game::exe::var::rdata::rdata_CF8C08;   // table of functions
constexpr u32 kTable_AirFieldSite = game::exe::var::rdata::rdata_CF89F8;   // table of functions
constexpr u32 kTable_AirField_ = game::exe::var::rdata::rdata_CF8BEC;   // table of functions
constexpr u32 kTable_AirField__ = game::exe::var::rdata::rdata_CF8BE4;   // table of functions
constexpr u32 kTable_AirField___ = game::exe::var::rdata::rdata_CF8BE0;   // table of functions
constexpr u32 kTable_AirField____ = game::exe::var::rdata::rdata_CF8BD8;   // table of functions
constexpr u32 kTable_AirField_____ = game::exe::var::rdata::rdata_CF8BC0;   // table of functions
constexpr u32 kTable_AirField______ = game::exe::var::rdata::rdata_CF8BBC;   // table of functions
constexpr u32 kTable_AirField_______ = game::exe::var::rdata::rdata_CF8BA0;   // table of functions
constexpr u32 kTable_AirOpsSite = game::exe::var::rdata::rdata_CF8948;   // table of functions
constexpr u32 kTable_AirOpsSite_ = game::exe::var::rdata::rdata_CF899C;   // table of functions
constexpr u32 kTable_MotherShipSite = game::exe::vtable::Watcher;   // table of functions
constexpr u32 kText_RunwayLength = game::exe::var::text::RunwayLength;   // "RunwayLength"
constexpr u32 kText_RunwayWidth = game::exe::var::text::RunwayWidth;   // "RunwayWidth"
constexpr u32 kText_eN = game::exe::vtable::Node;   // "`eN"
constexpr u32 kText_eN_ = game::exe::var::text::eN;   // "`eN"
constexpr u32 kText_lastLandingTime = game::exe::var::text::lastLandingTime;   // "lastLandingTime"
constexpr u32 kText_planes = game::exe::var::text::planes;   // "planes"
constexpr u32 kText_readyPlane = game::exe::var::text::readyPlane;   // "readyPlane"
inline Ref<Object_23>& g_E188A8 = global<Ref<Object_23>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, game::exe::fn::other::BSP_SpatialIndex_DetachNode, self, {a1}); }
inline s32 SpatialNode_UnionShapeBounds(Word self) { return callVia<s32>(k3_0098B7D0, game::exe::fn::other::BSP_SpatialNode_UnionShapeBounds, self); }
inline s32 SpatialIndex_AttachNode(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0098BA10, game::exe::fn::physics::putInTree, self, {a1, a2, a3, a4}); }
inline Object_12* operator_new(Word a1) { return call<Object_12*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline s32 CollisionNode_InitFields(Word self) { return callVia<s32>(k3_004E6480, game::exe::fn::app::BSP_CollisionNode_InitFields, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 AirOpsBlock_SetRunwayDimensions(Word self, Word a1, Word a2) { return callVia<s32>(k3_006BF0D0, game::exe::fn::other::BSP_AirOpsBlock_SetRunwayDimensions, self, {a1, a2}); }
inline s32 AirOpsBlock_CreateHolder(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0D20, game::exe::fn::other::BSP_AirOpsBlock_CreateHolder, self, {a1, a2, a3}); }
inline s32 AirOpsBlock_Destruct(Word self) { return callVia<s32>(k3_006CA410, game::exe::fn::unitLife::destructAirBase, self); }
inline s32 AirOpsBlock_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_006CAC00, game::exe::fn::unitLife::constructAirBase, self, {a1}); }
inline s32 AirOps_LoadFromScene(Word self, Word a1) { return callVia<s32>(k3_006CADD0, game::exe::fn::other::BSP_AirOps_LoadFromScene, self, {a1}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 AirOpsSite_PushOccupant(Word self, Word a1) { return callVia<s32>(k3_006CE910, game::exe::fn::other::BSP_AirOpsSite_PushOccupant, self, {a1}); }
inline s32 AirOpsSiteOccupants_OnNotify(Word self, Word a1) { return callVia<s32>(k3_006CEFF0, game::exe::fn::other::BSP_AirOpsSiteOccupants_OnNotify, self, {a1}); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006CF0A0, game::exe::fn::other::BSP_SaveReader_ReadObserverRef, self, edx_, {a1, a2}); }
inline AirOpsSite* AirOpsSite_Construct(Word self) { return callVia<AirOpsSite*>(k3_006CF100, game::exe::fn::other::BSP_AirOpsSite_Construct, self); }
inline s32 AirFieldRunwayShape_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006D1990, game::exe::fn::planes::BSP_AirFieldRunwayShape_Construct, self, {a1, a2, a3, a4}); }
inline AirField* AirField_Construct(Word self, Word a1) { return callVia<AirField*>(k3_006D1C20, game::exe::fn::planes::BSP_AirField_Construct, self, {a1}); }
inline Object_25* UnitGunneryAi_Construct(Word self) { return callVia<Object_25*>(k3_00864580, game::exe::fn::units::gunners, self); }
inline Object_19* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_19*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, game::exe::fn::other::BSP_PropertyBag_GetSkill, self); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return callVia<s32>(k3_00955420, game::exe::fn::units::initializeScene, self); }
inline s32 UnitGameObject_Destruct(Word self) { return callVia<s32>(k3_00959940, game::exe::fn::unitGameObject::destruct, self); }
inline s32 UnitGameObject_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0095CC90, game::exe::fn::unitLife::constructBuilding, self, {a1, a2}); }
}
}
