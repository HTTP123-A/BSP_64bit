#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7752d0_types.h"

namespace game::h7752d0 {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03070;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02FA8;   // table of functions
constexpr u32 kTable_SessionMessage23 = game::exe::var::rdata::rdata_D030E8;   // table of functions
constexpr u32 kTable_SessionMessage24 = game::exe::var::rdata::rdata_D036E4;   // table of functions
constexpr u32 kTable_SessionMessage31 = game::exe::var::rdata::rdata_D03110;   // table of functions
constexpr u32 kTable_SessionMessage37 = game::exe::var::rdata::rdata_D030C0;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_Session_ = game::exe::var::rdata::rdata_D030D4;   // table of functions
constexpr u32 kTable_Session__ = game::exe::var::rdata::rdata_D030FC;   // table of functions
constexpr u32 kTable_Session___ = game::exe::var::rdata::rdata_CEB138;   // table of functions
constexpr u32 kText_ADD_PLAYER__Server_d_d_d_d_Peer_d_d_d_d = game::exe::var::text::ADD_PLAYER_Server_d_d_d_d_Peer_d_d_d_d;   // "_ADD_PLAYER_ Server:%d.%d.%d.%d Peer:%d.%d.%d.%d"
constexpr u32 kText_MMultiPlayer_ServerAddPlayer_slot_d_d_pr = game::exe::var::text::MMultiPlayer_ServerAddPlayer_slot_d_d_pr;   // "MMultiPlayer::ServerAddPlayer: slot: %d/%d, private: %d/%d, will: %d  Rank:[%d,%d]"
constexpr u32 kText_P2P_VOICE___PeerTableToC_S_d_d_d_d_P_d_d = game::exe::var::text::P2P_VOICE_PeerTableToC_S_d_d_d_d_P_d_d_d;   // "__P2P_VOICE__ PeerTableToC S:%d.%d.%d.%d P:%d.%d.%d.%d"
constexpr u32 kText_Sending_PIMPS_to_new_client_d = game::exe::var::text::Sending_PIMPS_to_new_client_d;   // "Sending PIMPS to new client %d:"
constexpr u32 kText_player_d_pimp_d_d = game::exe::var::text::player_d_pimp_d_d;   // " player: %d pimp %d/%d"
constexpr u32 kText_player_d_unlock_unit_d = game::exe::var::text::player_d_unlock_unit_d;   // " player: %d unlock unit %d"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<void>& g_F88A38 = global<Ref<void>>(game::exe::var::data::data_F88A38);
namespace exe {
inline s32 function_A4D434(Word a1, Word a2) { return callVia<s32>(k3_00A4D434, game::exe::fn::network::fn_A4D434, 0, {a1, a2}); }
inline s32 function_A4D49A(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D49A, game::exe::fn::network::fn_A4D49A, 0, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
template <class... A> s32 function_4254B0(A... a) { return call<s32>(game::exe::fn::planes::complain, 0, {Word(a)...}); }
inline Object_11* Game_ClaimParticipantRecord(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<Object_11*>(k3_004BB440, game::exe::fn::other::BSP_Game_ClaimParticipantRecord, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline bool SessionFilter_ReadRankSetting(Word self) { return callVia<bool>(k3_00574050, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, self); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_Session_PostSystemChatLine, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline SessionMessage* SessionMessage05_BuildServerInfo(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<SessionMessage*>(k3_0076B670, game::exe::fn::network::BSP_SessionMessage05_BuildServerInfo, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline SessionMessage* SessionMessage04_BuildAddPlayer(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25, Word a26, Word a27, Word a28, Word a29, Word a30, Word a31, Word a32) { return callVia<SessionMessage*>(k3_0076B760, game::exe::fn::network::BSP_SessionMessage04_BuildAddPlayer, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, game::exe::fn::network::BSP_Session_HostSelectPlayer, self, {a1, a2}); }
inline s32 SessionInfo_RecountSlots(Word self) { return callVia<s32>(k3_0076DBE0, game::exe::fn::network::BSP_SessionInfo_RecountSlots, self); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline SessionMessage* SessionMessage18_BuildSubScene(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_007710E0, game::exe::fn::network::BSP_SessionMessage18_BuildSubScene, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline float Session_AveragePeerQuality(Word self) { return callFloatVia(k3_00786030, game::exe::fn::network::BSP_Session_AveragePeerQuality, self); }
inline s32 function_7F7D90(Word self) { return callVia<s32>(k3_007F7D90, game::exe::fn::network::fn_7F7D90, self); }
inline s32 Session_SendMessageE3(Word a1) { return callVia<s32>(k3_007F8690, game::exe::fn::network::BSP_Session_SendMessageE3, 0, {a1}); }
}
}
