// xplanes84ca50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes84ca50e_types.h"

namespace game::xplanes84ca50e {
constexpr u32 kTable_PlaneSquadronCommandBlock = game::exe::var::rdata::rdata_D0BD98;   // table of functions
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
namespace exe {
inline s32 SquadronAutoTarget_ClearLatches(Word self, Word a1) { return callVia<s32>(k3_009F6DD0, game::exe::fn::ai::BSP_SquadronAutoTarget_ClearLatches, self, {a1}); }
inline SquadronAutoTarget* SquadronAutoTarget_Construct(Word self, Word a1, Word a2) { return callVia<SquadronAutoTarget*>(k3_009F7590, game::exe::fn::ai::BSP_SquadronAutoTarget_Construct, self, {a1, a2}); }
inline SmallReconPlaneUnitInstance* operator_new(Word a1) { return call<SmallReconPlaneUnitInstance*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline Object_7* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_7*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline Object_13* CommandTarget_ResolveObject(Word self) { return callVia<Object_13*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline u8 Entity_VKindIs1Or2(Word self) { return callVia<u8>(k3_006BC030, game::exe::fn::planes::isAttackOrder, self); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, game::exe::fn::planes::countOrders, self); }
inline bool WeaponDirector_HasFreeCommandSlot(Word self, Word a1) { return callVia<bool>(k3_0071C0C0, game::exe::fn::weapons::BSP_WeaponDirector_HasFreeCommandSlot, self, {a1}); }
inline s32 WeaponDirector_ResetCompletionState(Word self, Word a1) { return callVia<s32>(k3_0071C130, game::exe::fn::weapons::BSP_WeaponDirector_ResetCompletionState, self, {a1}); }
inline bool WeaponDirector_SlotHasActiveOrder(Word self, Word a1) { return callVia<bool>(k3_0071DEE0, game::exe::fn::weapons::BSP_WeaponDirector_SlotHasActiveOrder, self, {a1}); }
inline bool WeaponDirector_TargetStillValid(Word self, Word a1, Word a2) { return callVia<bool>(k3_0071EDD0, game::exe::fn::director::stillValid, self, {a1, a2}); }
inline s32 CommandControllerBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00720180, game::exe::fn::director::constructBase, self, {a1}); }
inline s32 PlaneUnit_DetachFromWorldLists(Word self) { return callVia<s32>(k3_0074E610, game::exe::fn::plane::leaves, self); }
inline s32 PilotControl_SetAttackMode(Word self, Word a1) { return callVia<s32>(k3_007ED3F0, game::exe::fn::planes::BSP_PilotControl_SetAttackMode, self, {a1}); }
inline s32 PlaneSquadron_EndLandingAndRequestLeader(Word self) { return callVia<s32>(k3_007EFB60, game::exe::fn::planes::BSP_PlaneSquadron_EndLandingAndRequestLeader, self); }
inline Unit* SmallReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<Unit*>(k3_0084C920, game::exe::fn::planes::BSP_SmallReconPlaneUnitInstance_Construct, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
}
}
