// xlayout77f090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout77f090e_types.h"

namespace game::xlayout77f090e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D03804;   // table of functions
inline u8& g_E0AF20 = global<u8>(game::exe::var::unitLife::deathsAreSent);
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
inline Ref<Object_33>& g_F1B14C = global<Ref<Object_33>>(game::exe::var::data::data_F1B14C);
inline Ref<Object_32>* const table_F56550 = &global<Ref<Object_32>>(game::exe::var::data::data_F56550);
inline Ref<MultiScore>* const table_F86550 = &global<Ref<MultiScore>>(game::exe::var::data::data_F86550);
inline u8& g_F87190 = global<u8>(game::exe::var::data::data_F87190);
inline Ref<Object_9>& g_F87198 = global<Ref<Object_9>>(game::exe::var::data::data_F87198);
inline Ref<Object_28>& g_F871A4 = global<Ref<Object_28>>(game::exe::var::data::data_F871A4);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline Session* EntityHandleTable_Resolve(Word self) { return callVia<Session*>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline Object_21* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_21*>(k3_0070D070, game::exe::fn::unitGroup::memberRecordAt, self, {a1}); }
inline s32 Unit_ApplyRoleOwnerSlots(Word self) { return callVia<s32>(k3_0077A5D0, game::exe::fn::other::BSP_Unit_ApplyRoleOwnerSlots, self); }
inline Object_29* SessionDeferred_AllocateMessageNode(Word a1, Word a2, Word a3) { return callVia<Object_29*>(k3_0077BAC0, game::exe::fn::network::BSP_SessionDeferred_AllocateMessageNode, 0, {a1, a2, a3}); }
inline s32 UnitGroup_HandOverLeadership(Word self, Word a1) { return callVia<s32>(k3_0077BD70, game::exe::fn::ships::BSP_UnitGroup_HandOverLeadership, self, {a1}); }
inline s32 Session_DeliverEntitySyncMessage(Word self, Word a1) { return callVia<s32>(k3_0077C710, game::exe::fn::network::BSP_Session_DeliverEntitySyncMessage, self, {a1}); }
inline s32 UnitGroup_ReleaseMember(Word self, Word a1) { return callVia<s32>(k3_0077C980, game::exe::fn::unitLife::leaveGroup, self, {a1}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_0077DDA0, game::exe::fn::other::STL_xlen_throw_0077dda0, self, {a1}); }
inline s32 UnitGroup_JoinOrMerge(Word self, Word a1) { return callVia<s32>(k3_0077F940, game::exe::fn::other::BSP_UnitGroup_JoinOrMerge, self, {a1}); }
inline s32 Session_DispatchEntityMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_00780120, game::exe::fn::network::BSP_Session_DispatchEntityMessage, self, {a1, a2}); }
inline s32 ReconDetection_SetLevelAndDetector(Word self, Word a1, Word a2) { return callVia<s32>(k3_00805C60, game::exe::fn::other::BSP_ReconDetection_SetLevelAndDetector, self, {a1, a2}); }
inline s32 WarningManager_ReportNewUnit(Word self, Word a1) { return callVia<s32>(k3_00977CD0, game::exe::fn::other::BSP_WarningManager_ReportNewUnit, self, {a1}); }
}
}
