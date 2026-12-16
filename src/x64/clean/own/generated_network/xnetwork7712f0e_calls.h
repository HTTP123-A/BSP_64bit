// xnetwork7712f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7712f0e_types.h"

namespace game::xnetwork7712f0e {
constexpr u32 kTable_Session = 0xD03070;   // table of functions
constexpr u32 kTable_SessionMessage07 = 0xD03188;   // table of functions
constexpr u32 kTable_SessionMessage26 = 0xD03084;   // table of functions
constexpr u32 kTable_SessionMessage27 = 0xD03098;   // table of functions
constexpr u32 kTable_SessionMessage28 = 0xD030AC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_Session_ = 0xD030D4;   // table of functions
constexpr u32 kTable_Session__ = 0xD030FC;   // table of functions
constexpr u32 kTable_Session___ = 0xD03124;   // table of functions
constexpr u32 kText_MMultiPlayer_SetMuted_XUserAreUsersFrien = 0xD03B0C;   // "MMultiPlayer::SetMuted(), XUserAreUsersFriends return: %d"
constexpr u32 kText_MMultiPlayer_SetMuted_XUserCheckPrivileg = 0xD03AD0;   // "MMultiPlayer::SetMuted(), XUserCheckPrivilege return: %d"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
inline Ref<Object_14>& g_E19698 = global<Ref<Object_14>>(0xE19698);
inline Ref<Object_31>& g_E198AC = global<Ref<Object_31>>(0xE198AC);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(0xE198C4);
inline s32& g_F88C30 = global<s32>(0xF88C30);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_36>& g_1090AB0 = global<Ref<Object_36>>(0x1090AB0);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 function_A4D47C(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D47C, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D482(Word a1, Word a2, Word a3) { return call<s32>(0xA4D482, 0, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(0x515BC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x5CF320, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 MultiGameLobby_PromptSwapSlotRequest(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x5D8800, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_ShowSwapSlotRefused(Word edx_, Word ebx_) { return callWith<s32>(0x5D8950, {{&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, 0x5D9D60, self); }
inline s32 InGameInterface_StoreField1C(Word self, Word a1) { return callVia<s32>(k3_00644220, 0x644220, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline SessionMessage* SessionMessage17_Construct(Word self) { return callVia<SessionMessage*>(k3_0075D3F0, 0x75D3F0, self); }
inline s32 SessionMessage08_Destroy(Word self) { return callVia<s32>(k3_00765ED0, 0x765ED0, self); }
inline s32 SessionMessage09_Destroy(Word self) { return callVia<s32>(k3_007662A0, 0x7662A0, self); }
inline bool SessionStartGate_TickCounter(Word self) { return call<bool>(0x76B400, self); }
inline SessionMessage28* SessionMessage28_BuildSwapSlotRefuse(Word self, Word a1, Word a2) { return callVia<SessionMessage28*>(k3_0076BA80, 0x76BA80, self, {a1, a2}); }
inline SessionMessage* SessionMessage40_BuildMuteRemoteVoice(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<SessionMessage*>(0x76BFE0, self, {a1, a2, a3, a4, a5}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, 0x76C840, self, {a1, a2}); }
inline s32 Session_SetPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0076CA40, 0x76CA40, self, {a1, a2, a3}); }
inline s32 Session_SetSlotAiEnabled(Word self, Word a1, Word a2) { return call<s32>(0x76CB90, self, {a1, a2}); }
inline s32 Session_BroadcastStartGateState(Word self) { return callVia<s32>(k3_0076FEC0, 0x76FEC0, self); }
inline s32 Session_SetPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770750, 0x770750, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline SessionMessage28* SessionMessage08_BuildSceneName(Word self, Word a1, Word a2, Word a3) { return call<SessionMessage28*>(0x770FF0, self, {a1, a2, a3}); }
inline SessionMessage28* SessionMessage09_BuildSceneIndex(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<SessionMessage28*>(k3_00771190, 0x771190, self, {a1, a2, a3, a4}); }
inline s32 Session_ClientEnterPlay(Word self) { return callVia<s32>(k3_007712F0, 0x7712F0, self); }
inline s32 VoiceMuteTable_SetMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00778780, 0x778780, self, {a1, a2, a3, a4}); }
inline s32 VoiceMuteTable_ClearMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007787C0, 0x7787C0, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, 0x7848F0, self); }
inline s32 MissionClock_ResetState(Word a1) { return callVia<s32>(k3_00874640, 0x874640, 0, {a1}); }
inline s32 PowerUpManager_BroadcastCommandBuildingBindings() { return call<s32>(0x8EB710, 0); }
}
}
