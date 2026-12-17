// xnetwork7712f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7712f0e_types.h"

namespace game::xnetwork7712f0e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03070;   // table of functions
constexpr u32 kTable_SessionMessage07 = game::exe::var::rdata::rdata_D03188;   // table of functions
constexpr u32 kTable_SessionMessage26 = game::exe::var::rdata::rdata_D03084;   // table of functions
constexpr u32 kTable_SessionMessage27 = game::exe::var::rdata::rdata_D03098;   // table of functions
constexpr u32 kTable_SessionMessage28 = game::exe::var::rdata::rdata_D030AC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_Session_ = game::exe::var::rdata::rdata_D030D4;   // table of functions
constexpr u32 kTable_Session__ = game::exe::var::rdata::rdata_D030FC;   // table of functions
constexpr u32 kTable_Session___ = game::exe::var::rdata::rdata_D03124;   // table of functions
constexpr u32 kText_MMultiPlayer_SetMuted_XUserAreUsersFrien = game::exe::var::text::MMultiPlayer_SetMuted_XUserAreUsersFrien;   // "MMultiPlayer::SetMuted(), XUserAreUsersFriends return: %d"
constexpr u32 kText_MMultiPlayer_SetMuted_XUserCheckPrivileg = game::exe::var::text::MMultiPlayer_SetMuted_XUserCheckPrivileg;   // "MMultiPlayer::SetMuted(), XUserCheckPrivilege return: %d"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
inline Ref<Object_14>& g_E19698 = global<Ref<Object_14>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_31>& g_E198AC = global<Ref<Object_31>>(game::exe::var::menus::main);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(game::exe::var::view);
inline s32& g_F88C30 = global<s32>(game::exe::var::modifiers);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_36>& g_1090AB0 = global<Ref<Object_36>>(game::exe::var::timer);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 function_A4D47C(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D47C, game::exe::fn::network::fn_A4D47C, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D482(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D482, game::exe::fn::network::fn_A4D482, 0, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_Leave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_Session_PostSystemChatLine, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 MultiGameLobby_PromptSwapSlotRequest(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_PromptSwapSlotRequest, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_ShowSwapSlotRefused(Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ShowSwapSlotRefused, {{&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, game::exe::fn::network::BSP_MultiGameLobby_OnLocalSlotChanged, self); }
inline s32 InGameInterface_StoreField1C(Word self, Word a1) { return callVia<s32>(k3_00644220, game::exe::fn::other::BSP_InGameInterface_StoreField1C, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline SessionMessage* SessionMessage17_Construct(Word self) { return callVia<SessionMessage*>(k3_0075D3F0, game::exe::fn::network::BSP_SessionMessage17_Construct, self); }
inline s32 SessionMessage08_Destroy(Word self) { return callVia<s32>(k3_00765ED0, game::exe::fn::network::BSP_SessionMessage08_Destroy, self); }
inline s32 SessionMessage09_Destroy(Word self) { return callVia<s32>(k3_007662A0, game::exe::fn::network::BSP_SessionMessage09_Destroy, self); }
inline bool SessionStartGate_TickCounter(Word self) { return callVia<bool>(k3_0076B400, game::exe::fn::network::BSP_SessionStartGate_TickCounter, self); }
inline SessionMessage28* SessionMessage28_BuildSwapSlotRefuse(Word self, Word a1, Word a2) { return callVia<SessionMessage28*>(k3_0076BA80, game::exe::fn::network::BSP_SessionMessage28_BuildSwapSlotRefuse, self, {a1, a2}); }
inline SessionMessage* SessionMessage40_BuildMuteRemoteVoice(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<SessionMessage*>(k3_0076BFE0, game::exe::fn::sound::BSP_SessionMessage40_BuildMuteRemoteVoice, self, {a1, a2, a3, a4, a5}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, game::exe::fn::network::BSP_Session_HostSelectPlayer, self, {a1, a2}); }
inline s32 Session_SetPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0076CA40, game::exe::fn::network::BSP_Session_SetPlayerReady, self, {a1, a2, a3}); }
inline s32 Session_SetSlotAiEnabled(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CB90, game::exe::fn::network::BSP_Session_SetSlotAiEnabled, self, {a1, a2}); }
inline s32 Session_BroadcastStartGateState(Word self) { return callVia<s32>(k3_0076FEC0, game::exe::fn::network::BSP_Session_BroadcastStartGateState, self); }
inline s32 Session_SetPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770750, game::exe::fn::render::BSP_Session_SetPlayerSurrender, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline SessionMessage28* SessionMessage08_BuildSceneName(Word self, Word a1, Word a2, Word a3) { return callVia<SessionMessage28*>(k3_00770FF0, game::exe::fn::network::BSP_SessionMessage08_BuildSceneName, self, {a1, a2, a3}); }
inline SessionMessage28* SessionMessage09_BuildSceneIndex(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<SessionMessage28*>(k3_00771190, game::exe::fn::network::BSP_SessionMessage09_BuildSceneIndex, self, {a1, a2, a3, a4}); }
inline s32 Session_ClientEnterPlay(Word self) { return callVia<s32>(k3_007712F0, game::exe::fn::network::BSP_Session_ClientEnterPlay, self); }
inline s32 VoiceMuteTable_SetMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00778780, game::exe::fn::sound::BSP_VoiceMuteTable_SetMuted, self, {a1, a2, a3, a4}); }
inline s32 VoiceMuteTable_ClearMuted(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007787C0, game::exe::fn::sound::BSP_VoiceMuteTable_ClearMuted, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers, self); }
inline s32 MissionClock_ResetState(Word a1) { return callVia<s32>(k3_00874640, game::exe::fn::script::BSP_MissionClock_ResetState, 0, {a1}); }
inline s32 PowerUpManager_BroadcastCommandBuildingBindings() { return callVia<s32>(k3_008EB710, game::exe::fn::camera::BSP_PowerUpManager_BroadcastCommandBuildingBindi, 0); }
}
}
