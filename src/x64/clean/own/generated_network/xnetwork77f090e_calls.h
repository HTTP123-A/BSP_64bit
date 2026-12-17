// xnetwork77f090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork77f090e_types.h"

namespace game::xnetwork77f090e {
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
inline s32 LuaStateOwner_DoBuffer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B65EC0, game::exe::fn::script::BSP_LuaStateOwner_DoBuffer, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline MultiScore* operator_new(Word a1) { return call<MultiScore*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline Session* EntityHandleTable_Resolve(Word self) { return callVia<Session*>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline bool Unit_IsRoleOpenToSlot(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059BBD0, game::exe::fn::unit::roleOpenToSlot, self, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline Object_21* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_21*>(k3_0070D070, game::exe::fn::unitGroup::memberRecordAt, self, {a1}); }
inline s32 UnitGroup_ApplyFormationShape(Word self, Word a1) { return callVia<s32>(k3_0070EFD0, game::exe::fn::unitGroup::applyFormationShape, self, {a1}); }
inline s32 WeaponDirector_ApplyGameUnitMessage(Word self, Word a1) { return callVia<s32>(k3_00721A40, game::exe::fn::weapons::BSP_WeaponDirector_ApplyGameUnitMessage, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 EntityWeaponDirectorRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00778820, game::exe::fn::weapons::BSP_EntityWeaponDirectorRef_Construct, self, {a1}); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
inline s32 SessionMessage_ROLEOWNER_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007796F0, game::exe::fn::network::BSP_SessionMessage_ROLEOWNER_Construct, self, {a1, a2, a3, a4}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 Unit_ApplyRoleOwnerSlots(Word self) { return callVia<s32>(k3_0077A5D0, game::exe::fn::other::BSP_Unit_ApplyRoleOwnerSlots, self); }
inline Object_29* SessionDeferred_AllocateMessageNode(Word a1, Word a2, Word a3) { return callVia<Object_29*>(k3_0077BAC0, game::exe::fn::network::BSP_SessionDeferred_AllocateMessageNode, 0, {a1, a2, a3}); }
inline Object_8* function_77BC30() { return callVia<Object_8*>(k3_0077BC30, game::exe::fn::other::fn_77BC30, 0); }
inline s32 UnitGroup_HandOverLeadership(Word self, Word a1) { return callVia<s32>(k3_0077BD70, game::exe::fn::ships::BSP_UnitGroup_HandOverLeadership, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 Session_DeliverEntitySyncMessage(Word self, Word a1) { return callVia<s32>(k3_0077C710, game::exe::fn::network::BSP_Session_DeliverEntitySyncMessage, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 UnitGroup_ReleaseMember(Word self, Word a1) { return callVia<s32>(k3_0077C980, game::exe::fn::unitLife::leaveGroup, self, {a1}); }
inline s32 GameParticipant_BindObservedEndpoint(Word self, Word a1) { return callVia<s32>(k3_0077CC50, game::exe::fn::other::BSP_GameParticipant_BindObservedEndpoint, self, {a1}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_0077DDA0, game::exe::fn::other::STL_xlen_throw_0077dda0, self, {a1}); }
inline s32 function_77E500(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077E500, game::exe::fn::other::fn_77E500, self, {a1, a2}); }
inline s32 function_77E740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0077E740, game::exe::fn::other::fn_77E740, self, {a1, a2, a3, a4, a5}); }
inline s32 NetEntity_AddPeerHolder(Word self, Word a1) { return callVia<s32>(k3_0077EB50, game::exe::fn::network::BSP_NetEntity_AddPeerHolder, self, {a1}); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return callVia<u8*>(k3_0077EDF0, game::exe::fn::role::toBeShown, self, {a1}); }
inline s32 Unit_ApplyDelayedEntityMessage(Word self, Word a1) { return callVia<s32>(k3_0077F7B0, game::exe::fn::other::BSP_Unit_ApplyDelayedEntityMessage, self, {a1}); }
inline s32 UnitGroup_JoinOrMerge(Word self, Word a1) { return callVia<s32>(k3_0077F940, game::exe::fn::other::BSP_UnitGroup_JoinOrMerge, self, {a1}); }
inline bool Session_DispatchEntityKindMessage(Word self, Word a1, Word a2) { return callVia<bool>(k3_0077FE80, game::exe::fn::network::BSP_Session_DispatchEntityKindMessage, self, {a1, a2}); }
inline s32 Session_DispatchEntityMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_00780120, game::exe::fn::network::BSP_Session_DispatchEntityMessage, self, {a1, a2}); }
inline s32 SessionDeferred_CreateHead() { return callVia<s32>(k3_00780830, game::exe::fn::network::BSP_SessionDeferred_CreateHead, 0); }
inline s32 MultiScore_Construct(Word self, Word a1) { return callVia<s32>(k3_00780DB0, game::exe::fn::other::BSP_MultiScore_Construct, self, {a1}); }
inline s32 ReconDetection_SetLevelAndDetector(Word self, Word a1, Word a2) { return callVia<s32>(k3_00805C60, game::exe::fn::other::BSP_ReconDetection_SetLevelAndDetector, self, {a1, a2}); }
inline s32 Unit_AimTurningGunsToRest(Word self) { return callVia<s32>(k3_0080E290, game::exe::fn::weapons::BSP_Unit_AimTurningGunsToRest, self); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, game::exe::fn::planes::enableNode, self, {a1}); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, game::exe::fn::planes::disableNode, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 UnitSetRole(Word self, Word a1) { return callVia<s32>(k3_009278A0, game::exe::fn::other::BSP_UnitSetRole, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
inline s32 WarningManager_ReportNewUnit(Word self, Word a1) { return callVia<s32>(k3_00977CD0, game::exe::fn::other::BSP_WarningManager_ReportNewUnit, self, {a1}); }
}
}
