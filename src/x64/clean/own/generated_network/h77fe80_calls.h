#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h77fe80_types.h"

namespace game::h77fe80 {
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline Object_7* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_7*>(k3_0070D070, 0x70D070, self, {a1}); }
inline s32 UnitGroup_ApplyFormationShape(Word self, Word a1) { return call<s32>(0x70EFD0, self, {a1}); }
inline s32 Unit_ApplyRoleOwnerSlots(Word self) { return callVia<s32>(k3_0077A5D0, 0x77A5D0, self); }
inline s32 UnitGroup_HandOverLeadership(Word self, Word a1) { return call<s32>(0x77BD70, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, 0x77C7B0, self, {a1, a2}); }
inline s32 UnitGroup_ReleaseMember(Word self, Word a1) { return callVia<s32>(k3_0077C980, 0x77C980, self, {a1}); }
inline s32 UnitGroup_JoinOrMerge(Word self, Word a1) { return callVia<s32>(k3_0077F940, 0x77F940, self, {a1}); }
inline s32 WarningManager_ReportNewUnit(Word self, Word a1) { return call<s32>(0x977CD0, self, {a1}); }
}
}
