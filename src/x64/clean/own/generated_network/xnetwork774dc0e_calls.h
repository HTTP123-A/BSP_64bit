// xnetwork774dc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork774dc0e_types.h"

namespace game::xnetwork774dc0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SessionMessage = 0xD03754;   // table of functions
inline float& g_E0AF18 = global<float>(0xE0AF18);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline u8& g_F876A1 = global<u8>(0xF876A1);
inline u32& g_F88A34 = global<u32>(0xF88A34);
inline s32& g_F88A38 = global<s32>(0xF88A38);
inline Ref<Object_18>& g_F8A2FC = global<Ref<Object_18>>(0xF8A2FC);
inline Ref<Object_15>& g_F8ABE8 = global<Ref<Object_15>>(0xF8ABE8);
inline Ref<Object_37>& g_1090AB0 = global<Ref<Object_37>>(0x1090AB0);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBF9280, 0, {a1, a2, a3}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline bool SessionFilter_ReadRankSetting(Word self) { return callVia<bool>(k3_00574050, 0x574050, self); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_VOICEDATA_Destruct(Word self) { return callVia<s32>(k3_007674C0, 0x7674C0, self); }
inline s32 Session_UpdateTransport(Word self, Word a1) { return call<s32>(0x76AA00, self, {a1}); }
inline s32 Session_DrainMessageQueue(Word self) { return call<s32>(0x76C600, self); }
inline Object_4* Session_FindPlayerByXuid(Word a1, Word a2) { return callVia<Object_4*>(k3_0076D7D0, 0x76D7D0, 0, {a1, a2}); }
inline s32 function_76E850(Word self) { return call<s32>(0x76E850, self); }
inline s32* function_76E990() { return call<s32*>(0x76E990, 0); }
inline s32 Session_FlushOutboundStep(Word self, Word a1, Word a2) { return call<s32>(0x76FFC0, self, {a1, a2}); }
inline s32 Session_UpdateClientClockScale(Word self) { return callVia<s32>(k3_007700E0, 0x7700E0, self); }
inline s32 Session_HostRemovePeerPlayer(Word self, Word ebx_, Word a1) { return callWith<s32>(0x7702E0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Session_SendToUnmutedPlayers(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00770C50, 0x770C50, self, {a1, a2, a3, a4}); }
inline s32 Session_SendToTeamUnmuted(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x770D40, self, {a1, a2, a3, a4, a5}); }
inline s32 Session_HostRefreshScene(Word self, Word a1) { return callVia<s32>(k3_007717A0, 0x7717A0, self, {a1}); }
inline s32 Session_OnPeerRemoved(Word self, Word a1) { return call<s32>(0x772EC0, self, {a1}); }
inline s32 function_773740(Word self, Word a1) { return call<s32>(0x773740, self, {a1}); }
inline s32 function_774050(Word self) { return call<s32>(0x774050, self); }
inline s32 function_774150(Word self, Word a1) { return callVia<s32>(k3_00774150, 0x774150, self, {a1}); }
inline s32 function_7745A0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x7745A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Session_OnPeerAdded(Word self, Word a1) { return call<s32>(0x774AB0, self, {a1}); }
inline SessionMessage* SessionMessage_VOICEDATA_ConstructFromPacket(Word self, Word a1) { return callVia<SessionMessage*>(k3_00774DC0, 0x774DC0, self, {a1}); }
inline Object_10* function_774F40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<Object_10*>(k3_00774F40, 0x774F40, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline Object_11* function_7750E0(Word self, Word a1) { return callVia<Object_11*>(k3_007750E0, 0x7750E0, self, {a1}); }
inline s32 MMultiPlayer_ServerAddPlayer(Word self, Word a1) { return call<s32>(0x7752D0, self, {a1}); }
inline s32 PeerManager_PumpMessageQueues(Word self) { return callVia<s32>(k3_00776230, 0x776230, self); }
inline s32 Session_PumpReceiveQueue(Word self) { return call<s32>(0x777850, self); }
inline s32 Session_PumpStep(Word self, Word a1) { return call<s32>(0x778450, self, {a1}); }
inline s32 MNetworkServer_KickTimedOutPeers(Word self, Word a1) { return callVia<s32>(k3_00784C40, 0x784C40, self, {a1}); }
inline s32 MNetworkClient_CheckServerSilence(Word self, Word a1) { return call<s32>(0x7850E0, self, {a1}); }
inline s32 MNetworkClient_MergePendingHosts(Word self) { return callVia<s32>(k3_00785CC0, 0x785CC0, self); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, 0x7F7490, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, 0x8D4870, self); }
}
}
