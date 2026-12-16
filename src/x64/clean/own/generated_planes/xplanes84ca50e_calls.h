// xplanes84ca50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes84ca50e_types.h"

namespace game::xplanes84ca50e {
constexpr u32 kTable_PlaneSquadronCommandBlock = 0xD0BD98;   // table of functions
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
namespace exe {
inline s32 SquadronAutoTarget_ClearLatches(Word self, Word a1) { return callVia<s32>(k3_009F6DD0, 0x9F6DD0, self, {a1}); }
inline SquadronAutoTarget* SquadronAutoTarget_Construct(Word self, Word a1, Word a2) { return call<SquadronAutoTarget*>(0x9F7590, self, {a1, a2}); }
inline SmallReconPlaneUnitInstance* operator_new(Word a1) { return call<SmallReconPlaneUnitInstance*>(0xBF55BE, 0, {a1}); }
inline Object_7* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_7*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline Object_13* CommandTarget_ResolveObject(Word self) { return callVia<Object_13*>(k3_00521EA0, 0x521EA0, self); }
inline u8 Entity_VKindIs1Or2(Word self) { return callVia<u8>(k3_006BC030, 0x6BC030, self); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, 0x71BE60, self); }
inline bool WeaponDirector_HasFreeCommandSlot(Word self, Word a1) { return callVia<bool>(k3_0071C0C0, 0x71C0C0, self, {a1}); }
inline s32 WeaponDirector_ResetCompletionState(Word self, Word a1) { return callVia<s32>(k3_0071C130, 0x71C130, self, {a1}); }
inline bool WeaponDirector_SlotHasActiveOrder(Word self, Word a1) { return callVia<bool>(k3_0071DEE0, 0x71DEE0, self, {a1}); }
inline bool WeaponDirector_TargetStillValid(Word self, Word a1, Word a2) { return call<bool>(0x71EDD0, self, {a1, a2}); }
inline s32 CommandControllerBase_Construct(Word self, Word a1) { return call<s32>(0x720180, self, {a1}); }
inline s32 PlaneUnit_DetachFromWorldLists(Word self) { return callVia<s32>(k3_0074E610, 0x74E610, self); }
inline s32 PilotControl_SetAttackMode(Word self, Word a1) { return callVia<s32>(k3_007ED3F0, 0x7ED3F0, self, {a1}); }
inline s32 PlaneSquadron_EndLandingAndRequestLeader(Word self) { return callVia<s32>(k3_007EFB60, 0x7EFB60, self); }
inline Unit* SmallReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<Unit*>(k3_0084C920, 0x84C920, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
}
}
