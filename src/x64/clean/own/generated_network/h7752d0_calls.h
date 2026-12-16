#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7752d0_types.h"

namespace game::h7752d0 {
constexpr u32 kTable_Session = 0xD03070;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD02FA8;   // table of functions
constexpr u32 kTable_SessionMessage23 = 0xD030E8;   // table of functions
constexpr u32 kTable_SessionMessage24 = 0xD036E4;   // table of functions
constexpr u32 kTable_SessionMessage31 = 0xD03110;   // table of functions
constexpr u32 kTable_SessionMessage37 = 0xD030C0;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_Session_ = 0xD030D4;   // table of functions
constexpr u32 kTable_Session__ = 0xD030FC;   // table of functions
constexpr u32 kTable_Session___ = 0xCEB138;   // table of functions
constexpr u32 kText_ADD_PLAYER__Server_d_d_d_d_Peer_d_d_d_d = 0xD03D14;   // "_ADD_PLAYER_ Server:%d.%d.%d.%d Peer:%d.%d.%d.%d"
constexpr u32 kText_MMultiPlayer_ServerAddPlayer_slot_d_d_pr = 0xD03C88;   // "MMultiPlayer::ServerAddPlayer: slot: %d/%d, private: %d/%d, will: %d  Rank:[%d,%d]"
constexpr u32 kText_P2P_VOICE___PeerTableToC_S_d_d_d_d_P_d_d = 0xD03CDC;   // "__P2P_VOICE__ PeerTableToC S:%d.%d.%d.%d P:%d.%d.%d.%d"
constexpr u32 kText_Sending_PIMPS_to_new_client_d = 0xD03C64;   // "Sending PIMPS to new client %d:"
constexpr u32 kText_player_d_pimp_d_d = 0xD03C4C;   // " player: %d pimp %d/%d"
constexpr u32 kText_player_d_unlock_unit_d = 0xD03C30;   // " player: %d unlock unit %d"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<void>& g_F88A38 = global<Ref<void>>(0xF88A38);
namespace exe {
inline s32 function_A4D434(Word a1, Word a2) { return call<s32>(0xA4D434, 0, {a1, a2}); }
inline s32 function_A4D49A(Word a1, Word a2, Word a3) { return call<s32>(0xA4D49A, 0, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
template <class... A> s32 function_4254B0(A... a) { return call<s32>(0x4254B0, 0, {Word(a)...}); }
inline Object_11* Game_ClaimParticipantRecord(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<Object_11*>(k3_004BB440, 0x4BB440, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline bool SessionFilter_ReadRankSetting(Word self) { return callVia<bool>(k3_00574050, 0x574050, self); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x5CF320, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline SessionMessage* SessionMessage05_BuildServerInfo(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<SessionMessage*>(k3_0076B670, 0x76B670, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline SessionMessage* SessionMessage04_BuildAddPlayer(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25, Word a26, Word a27, Word a28, Word a29, Word a30, Word a31, Word a32) { return callVia<SessionMessage*>(k3_0076B760, 0x76B760, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, 0x76C840, self, {a1, a2}); }
inline s32 SessionInfo_RecountSlots(Word self) { return call<s32>(0x76DBE0, self); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline SessionMessage* SessionMessage18_BuildSubScene(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_007710E0, 0x7710E0, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline float Session_AveragePeerQuality(Word self) { return callFloatVia(k3_00786030, 0x786030, self); }
inline s32 function_7F7D90(Word self) { return call<s32>(0x7F7D90, self); }
inline s32 Session_SendMessageE3(Word a1) { return callVia<s32>(k3_007F8690, 0x7F8690, 0, {a1}); }
}
}
