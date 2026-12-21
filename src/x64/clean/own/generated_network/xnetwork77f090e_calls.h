#pragma once
#include "../generated_shared_layouts/xlayout77f090e_calls.h"

namespace game::xlayout77f090e::exe {
inline s32 LuaStateOwner_DoBuffer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B65EC0, game::exe::fn::script::BSP_LuaStateOwner_DoBuffer, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline MultiScore* operator_new(Word a1) { return call<MultiScore*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline bool Unit_IsRoleOpenToSlot(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059BBD0, game::exe::fn::unit::roleOpenToSlot, self, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 UnitGroup_ApplyFormationShape(Word self, Word a1) { return callVia<s32>(k3_0070EFD0, game::exe::fn::unitGroup::applyFormationShape, self, {a1}); }
inline s32 WeaponDirector_ApplyGameUnitMessage(Word self, Word a1) { return callVia<s32>(k3_00721A40, game::exe::fn::weapons::BSP_WeaponDirector_ApplyGameUnitMessage, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 EntityWeaponDirectorRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00778820, game::exe::fn::weapons::BSP_EntityWeaponDirectorRef_Construct, self, {a1}); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
inline s32 SessionMessage_ROLEOWNER_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007796F0, game::exe::fn::network::BSP_SessionMessage_ROLEOWNER_Construct, self, {a1, a2, a3, a4}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline Object_8* function_77BC30() { return callVia<Object_8*>(k3_0077BC30, game::exe::fn::other::fn_77BC30, 0); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 GameParticipant_BindObservedEndpoint(Word self, Word a1) { return callVia<s32>(k3_0077CC50, game::exe::fn::other::BSP_GameParticipant_BindObservedEndpoint, self, {a1}); }
inline s32 function_77E500(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077E500, game::exe::fn::other::fn_77E500, self, {a1, a2}); }
inline s32 function_77E740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0077E740, game::exe::fn::other::fn_77E740, self, {a1, a2, a3, a4, a5}); }
inline s32 NetEntity_AddPeerHolder(Word self, Word a1) { return callVia<s32>(k3_0077EB50, game::exe::fn::network::BSP_NetEntity_AddPeerHolder, self, {a1}); }
inline s32 Unit_ApplyDelayedEntityMessage(Word self, Word a1) { return callVia<s32>(k3_0077F7B0, game::exe::fn::other::BSP_Unit_ApplyDelayedEntityMessage, self, {a1}); }
inline bool Session_DispatchEntityKindMessage(Word self, Word a1, Word a2) { return callVia<bool>(k3_0077FE80, game::exe::fn::network::BSP_Session_DispatchEntityKindMessage, self, {a1, a2}); }
inline s32 SessionDeferred_CreateHead() { return callVia<s32>(k3_00780830, game::exe::fn::network::BSP_SessionDeferred_CreateHead, 0); }
inline s32 MultiScore_Construct(Word self, Word a1) { return callVia<s32>(k3_00780DB0, game::exe::fn::other::BSP_MultiScore_Construct, self, {a1}); }
inline s32 Unit_AimTurningGunsToRest(Word self) { return callVia<s32>(k3_0080E290, game::exe::fn::weapons::BSP_Unit_AimTurningGunsToRest, self); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, game::exe::fn::planes::enableNode, self, {a1}); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, game::exe::fn::planes::disableNode, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
