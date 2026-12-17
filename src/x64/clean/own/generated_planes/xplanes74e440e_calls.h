// xplanes74e440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes74e440e_types.h"

namespace game::xplanes74e440e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
namespace exe {
inline LargeReconPlaneUnitInstance* operator_new(Word a1) { return call<LargeReconPlaneUnitInstance*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline Object_9* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_9*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline s32 UnitInstance_DetachFromEarlyWorldLists(Word self) { return callVia<s32>(k3_006D3620, game::exe::fn::worldList::leaveListsOfBuilding, self); }
inline Unit* LargeReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<Unit*>(k3_0074E2D0, game::exe::fn::planes::BSP_LargeReconPlaneUnitInstance_Construct, self, {a1}); }
inline s32 PlaneUnit_DetachFromWorldLists(Word self) { return callVia<s32>(k3_0074E610, game::exe::fn::plane::leaves, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
}
}
