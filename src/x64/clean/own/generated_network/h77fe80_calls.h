#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h77fe80_types.h"

namespace game::h77fe80 {
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline Object_7* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_7*>(k3_0070D070, game::exe::fn::unitGroup::memberRecordAt, self, {a1}); }
inline s32 UnitGroup_ApplyFormationShape(Word self, Word a1) { return callVia<s32>(k3_0070EFD0, game::exe::fn::unitGroup::applyFormationShape, self, {a1}); }
inline s32 Unit_ApplyRoleOwnerSlots(Word self) { return callVia<s32>(k3_0077A5D0, game::exe::fn::other::BSP_Unit_ApplyRoleOwnerSlots, self); }
inline s32 UnitGroup_HandOverLeadership(Word self, Word a1) { return callVia<s32>(k3_0077BD70, game::exe::fn::ships::BSP_UnitGroup_HandOverLeadership, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 UnitGroup_ReleaseMember(Word self, Word a1) { return callVia<s32>(k3_0077C980, game::exe::fn::unitLife::leaveGroup, self, {a1}); }
inline s32 UnitGroup_JoinOrMerge(Word self, Word a1) { return callVia<s32>(k3_0077F940, game::exe::fn::other::BSP_UnitGroup_JoinOrMerge, self, {a1}); }
inline s32 WarningManager_ReportNewUnit(Word self, Word a1) { return callVia<s32>(k3_00977CD0, game::exe::fn::other::BSP_WarningManager_ReportNewUnit, self, {a1}); }
}
}
