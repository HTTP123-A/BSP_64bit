// xlayout772af0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout772af0e_types.h"

namespace game::xlayout772af0e {
constexpr u32 kTable_SessionMessage38 = game::exe::var::rdata::rdata_D0323C;   // table of functions
constexpr u32 kTable_SessionMessage39 = game::exe::var::rdata::rdata_D03250;   // table of functions
constexpr u32 kText_ONLINE_SESSION_MANAGER_PlayerIndex_d_Sta = game::exe::var::text::ONLINE_SESSION_MANAGER_PlayerIndex_d_Sta;   // " - - ONLINE - - SESSION_MANAGER PlayerIndex %d, State  %d"
constexpr u32 kText_P2P_VOICE___ServerReceiveAddRemoteVoice = game::exe::var::text::P2P_VOICE_ServerReceiveAddRemoteVoice;   // "__P2P_VOICE__   ServerReceiveAddRemoteVoice"
constexpr u32 kText_P2P_VOICE___ServerReceiveRemoveRemoteVoi = game::exe::var::text::P2P_VOICE_ServerReceiveRemoveRemoteVoice;   // "__P2P_VOICE__   ServerReceiveRemoveRemoteVoice"
constexpr u32 kText_Remove_Empty_Peer = game::exe::var::text::Remove_Empty_Peer;   // "Remove Empty Peer!"
constexpr u32 kText_Remove_Valid_Peer = game::exe::var::text::Remove_Valid_Peer;   // "Remove Valid Peer!"
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
constexpr u32 kText_x_UnregisterKey_remove_peer = game::exe::var::text::x_UnregisterKey_remove_peer;   // "%x UnregisterKey remove peer"
inline Ref<OnlineStats>& g_E188A8 = global<Ref<OnlineStats>>(game::exe::var::theGame);
inline Ref<Object_15>& g_F8A2FC = global<Ref<Object_15>>(game::exe::var::networkSession);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_38* function_76EA10(Word a1, Word a2, Word a3) { return callVia<Object_38*>(k3_0076EA10, game::exe::fn::network::fn_76EA10, 0, {a1, a2, a3}); }
inline s32 MMultiPlayer_SetMuted(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771630, game::exe::fn::network::BSP_MMultiPlayer_SetMuted, self, {a1, a2, a3}); }
inline s32 function_773600(Word self, Word a1) { return callVia<s32>(k3_00773600, game::exe::fn::other::fn_773600, self, {a1}); }
inline s32 VoiceMuteTable_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00778620, game::exe::fn::sound::BSP_VoiceMuteTable_Add, self, {a1, a2}); }
inline s32 GamePeerRows_AddPeer(Word self, Word a1) { return callVia<s32>(k3_007864E0, game::exe::fn::network::BSP_GamePeerRows_AddPeer, self, {a1}); }
}
}
