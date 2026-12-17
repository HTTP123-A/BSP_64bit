// xnetwork77a5d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork77a5d0e_types.h"

namespace game::xnetwork77a5d0e {
constexpr u32 kText__0hv = game::exe::var::text::n0hv;   // "0hv"
constexpr u32 kText_formation = game::exe::var::text::formation;   // "formation"
constexpr u32 kText_hasPlrCmd = game::exe::var::text::hasPlrCmd;   // "hasPlrCmd"
constexpr u32 kText_id = game::exe::var::text::id;   // "id"
constexpr u32 kText_lastBanto = game::exe::var::text::lastBanto;   // "lastBanto"
constexpr u32 kText_lastBantoPlayerIndex = game::exe::var::text::lastBantoPlayerIndex;   // "lastBantoPlayerIndex"
constexpr u32 kText_netEntity = game::exe::var::text::netEntity;   // "_netEntity"
constexpr u32 kText_reconData = game::exe::var::text::reconData;   // "_reconData"
inline u32& g_E0AF1C = global<u32>(game::exe::var::data::data_E0AF1C);
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
inline Ref<UnitInstance>& g_E188D8 = global<Ref<UnitInstance>>(game::exe::var::playerObject);
inline u8& g_E18DB7 = global<u8>(game::exe::var::data::data_E18DB7);
inline Ref<Object_27>& g_E198C4 = global<Ref<Object_27>>(game::exe::var::view);
inline u8& g_F87190 = global<u8>(game::exe::var::data::data_F87190);
inline Ref<Object_32>& g_F87198 = global<Ref<Object_32>>(game::exe::var::data::data_F87198);
namespace exe {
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
}
