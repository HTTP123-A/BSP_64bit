#pragma once
#include "../generated_shared_layouts/xlayout77a5d0e_calls.h"

namespace game::xlayout77a5d0e::exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 ObserverMember_WriteRef(Word self, Word a1) { return callVia<s32>(k3_0070E890, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890, self, {a1}); }
inline s32 SessionMessageRoot_StoreVtable(Word self) { return callVia<s32>(k3_0075B420, game::exe::fn::network::BSP_SessionMessageRoot_StoreVtable_0075b420, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_CAMERA_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00764960, game::exe::fn::camera::BSP_SessionMessage_CAMERA_Construct, self, {a1, a2}); }
inline s32 Session_EnqueueIncomingMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076E520, game::exe::fn::network::BSP_Session_EnqueueIncomingMessage, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 Session_SendMessageToHost(Word self, Word a1) { return callVia<s32>(k3_00779F90, game::exe::fn::network::BSP_Session_SendMessageToHost, self, {a1}); }
inline bool SessionMessage_IsPrivilegedKind(Word a1) { return callVia<bool>(k3_00779FF0, game::exe::fn::network::BSP_SessionMessage_IsPrivilegedKind, 0, {a1}); }
inline Object_6* NetEntityPeerHolder_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_6*>(k3_0077BA60, game::exe::fn::network::BSP_NetEntityPeerHolder_BuyNode, 0, {a1, a2, a3}); }
inline Object_31* STL_List_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_31*>(k3_0077BB00, game::exe::fn::other::STL_List_BuyNode_0077bb00, 0, {a1, a2, a3}); }
inline Object_29* function_77D980(Word self, Word a1, Word a2, Word a3) { return callVia<Object_29*>(k3_0077D980, game::exe::fn::network::fn_77D980, self, {a1, a2, a3}); }
inline s32 NetEntity_RemovePeerHolder(Word self, Word a1) { return callVia<s32>(k3_0077DA20, game::exe::fn::network::BSP_NetEntity_RemovePeerHolder, self, {a1}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_0077DD00, game::exe::fn::other::STL_xlen_throw_0077dd00, self, {a1}); }
inline s32 STL_xlen_throw_77DE40(Word self, Word a1) { return callVia<s32>(k3_0077DE40, game::exe::fn::other::STL_xlen_throw_0077de40, self, {a1}); }
inline s32 ReconDetectionSet_WriteArchive(Word self, Word a1) { return callVia<s32>(k3_00805020, game::exe::fn::files::BSP_ReconDetectionSet_WriteArchive, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
inline s32 GameEntity_SaveThinkTimingRoles(Word self, Word a1) { return callVia<s32>(k3_00928450, game::exe::fn::other::BSP_GameEntity_SaveThinkTimingRoles, self, {a1}); }
}
