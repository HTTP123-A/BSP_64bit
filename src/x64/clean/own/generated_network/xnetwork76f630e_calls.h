// xnetwork76f630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76f630e_types.h"

namespace game::xnetwork76f630e {
constexpr u32 kTable_SessionMessage06 = 0xD0305C;   // table of functions
constexpr u32 kTable_SessionMessage33 = 0xD036A8;   // table of functions
constexpr u32 kTable_SessionMessage34 = 0xD036BC;   // table of functions
constexpr u32 kText_MMultiPlayer_ServerRemovePlayer_slot_d_d = 0xD03A10;   // "MMultiPlayer::ServerRemovePlayer: slot: %d/%d, private: %d/%d, will: %d\n"
constexpr u32 kText_sent_MQuitMsg = 0xD039F8;   // "--- sent MQuitMsg"
inline float& g_E08178 = global<float>(0xE08178);
inline s32& g_E0AF1C = global<s32>(0xE0AF1C);
inline float& g_E0B6C8 = global<float>(0xE0B6C8);
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_21>& g_E19698 = global<Ref<Object_21>>(0xE19698);
inline Ref<Object_17>& g_E198AC = global<Ref<Object_17>>(0xE198AC);
inline Ref<Object_31>& g_E198B4 = global<Ref<Object_31>>(0xE198B4);
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(0xE198C4);
inline s32& g_F1AF2C = global<s32>(0xF1AF2C);
inline s32& g_F1AF30 = global<s32>(0xF1AF30);
inline u8& g_F876A1 = global<u8>(0xF876A1);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(0xF8A2FC);
namespace exe {
inline s32 function_4254B0_6(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6}); }
inline s32 MNetworkClientXLive_Create(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A41C70, 0xA41C70, self, edx_, {a1, a2}); }
inline s32 MNetworkServerXLive_Create(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00A42170, 0xA42170, self, edx_, {a1, a2, a3}); }
inline s32 XLiveSession_RemoveRemotePlayer(Word self, Word a1) { return callVia<s32>(k3_00A4B180, 0xA4B180, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, 0x42BE90, self); }
inline s32 SessionMessage19_Construct(Word self) { return callVia<s32>(k3_004B6050, 0x4B6050, self); }
inline bool Game_HasLocalPlayerSlot(Word self) { return callVia<bool>(k3_004B6BC0, 0x4B6BC0, self); }
inline s32 Game_ResetParticipantTable(Word self) { return callVia<s32>(k3_004BB160, 0x4BB160, self); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, 0x4BC890, self, {a1, a2}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, 0x4C6890, self, {a1}); }
inline s32 Game_ClearSceneRecords(Word self) { return callVia<s32>(k3_004C8900, 0x4C8900, self); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, 0x4C8950, self, {a1}); }
inline s32 Game_NotifyPlayerLeft(Word self, Word a1) { return call<s32>(0x4D0FC0, self, {a1}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline s32 Game_CheckMultiplayerPlayerCount(Word self) { return call<s32>(0x4D87B0, self); }
inline bool Game_BuildSceneRecord(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(0x4E1D70, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, 0x5CD160, self); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x5CF320, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 MultiGameLobby_SelectMapByName(Word self, Word a1, Word a2) { return call<s32>(0x5D92B0, self, {a1, a2}); }
inline s32 MultiGameLobby_OnSceneIndexReceived(Word self, Word ebx_) { return callWith<s32>(0x5E5AE0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PleaseWaitScreen_RenderFrameNow() { return callVia<s32>(k3_0060D570, 0x60D570, 0); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage34_Destroy(Word self) { return callVia<s32>(k3_00765D90, 0x765D90, self); }
inline SessionMessage* SessionMessage05_BuildServerInfo(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<SessionMessage*>(k3_0076B670, 0x76B670, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 SessionMessage2F_ResolveEntity(Word self) { return call<s32>(0x76BEA0, self); }
inline s32 Session_TickTransportCountdowns(Word self, Word a1) { return callVia<s32>(k3_0076C4A0, 0x76C4A0, self, {a1}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, 0x76C840, self, {a1, a2}); }
inline s32 SessionInfo_RecountSlots(Word self) { return call<s32>(0x76DBE0, self); }
inline s32 function_76E990() { return call<s32>(0x76E990, 0); }
inline s32 Session_RefreshFromOnlineSession(Word self) { return callVia<s32>(k3_0076F0E0, 0x76F0E0, self); }
inline s32 Session_StepEntityReplication(Word self, Word a1, Word a2) { return call<s32>(0x76F210, self, {a1, a2}); }
inline s32 Session_ReassignPeerUnits(Word a1) { return callVia<s32>(k3_0076F2B0, 0x76F2B0, 0, {a1}); }
inline Object_8* function_76F8A0(Word self) { return callVia<Object_8*>(k3_0076F8A0, 0x76F8A0, self); }
inline SessionMessage34* SessionMessage34_ConstructWithString(Word self, Word a1) { return callVia<SessionMessage34*>(k3_0076F9E0, 0x76F9E0, self, {a1}); }
inline s32 Session_SetPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770750, 0x770750, self, {a1, a2}); }
inline s32 GamePeerPairs_Reset(Word self) { return callVia<s32>(k3_00778590, 0x778590, self); }
inline s32 function_77E4C0(Word self) { return callVia<s32>(k3_0077E4C0, 0x77E4C0, self); }
inline s32 SessionTransport_StepCurrent(Word self) { return callVia<s32>(k3_00782870, 0x782870, self); }
inline s32 SessionTransport_SendLocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783DC0, 0x783DC0, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, 0x7848F0, self); }
inline bool MNetwork_ConsumeSinglePeerFlag1A(Word self) { return callVia<bool>(k3_00784CD0, 0x784CD0, self); }
inline s32 GamePeerRows_EnableProbes(Word self) { return callVia<s32>(k3_00785F90, 0x785F90, self); }
inline s32 GamePeerRows_DisableProbes(Word self) { return call<s32>(0x785FC0, self); }
inline float Session_AveragePeerQuality(Word self) { return callFloatVia(k3_00786030, 0x786030, self); }
inline s32 GamePeerRows_Update(Word self, Word a1) { return call<s32>(0x7866B0, self, {a1}); }
inline s32 GamePeerRows_Reset(Word self, Word a1) { return callVia<s32>(k3_007868C0, 0x7868C0, self, {a1}); }
inline s32 MovCam_SetRefPosRadius(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007A7070, 0x7A7070, self, {a1, a2, a3, a4, a5, a6}); }
}
}
