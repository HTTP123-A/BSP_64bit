// xnetwork772020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork772020e_types.h"

namespace game::xnetwork772020e {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding2;   // table of functions
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03034;   // table of functions
constexpr u32 kTable_SessionMessage10 = game::exe::var::rdata::rdata_D03138;   // table of functions
constexpr u32 kTable_SessionMessage11 = game::exe::var::rdata::rdata_D0314C;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_Session_ = game::exe::var::rdata::rdata_D03160;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_13>& g_E198AC = global<Ref<Object_13>>(game::exe::var::menus::main);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(game::exe::var::view);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(game::exe::var::networkSession);
namespace exe {
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_Leave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudCounters_ApplyCounterRecord(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::BSP_HudCounters_ApplyCounterRecord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MultiChatScreen_AddMessageUnlessMuted(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_005D0770, game::exe::fn::other::BSP_MultiChatScreen_AddMessageUnlessMuted, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Session_DismissLoadPrompt() { return callVia<s32>(k3_005D6CD0, game::exe::fn::network::BSP_Session_DismissLoadPrompt, 0); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, game::exe::fn::network::BSP_MultiGameLobby_OnLocalSlotChanged, self); }
inline s32 MultiGameLobby_OnSceneIndexReceived(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_OnSceneIndexReceived, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage33_Destroy(Word self) { return callVia<s32>(k3_00765C50, game::exe::fn::network::BSP_SessionMessage33_Destroy, self); }
inline s32 SessionMessage24_Destroy(Word self) { return callVia<s32>(k3_00766150, game::exe::fn::network::BSP_SessionMessage24_Destroy, self); }
inline s32 SessionMessage09_Destroy(Word self) { return callVia<s32>(k3_007662A0, game::exe::fn::network::BSP_SessionMessage09_Destroy, self); }
inline SessionMessage* SessionMessage33_ConstructChat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<SessionMessage*>(k3_0076F8C0, game::exe::fn::network::BSP_SessionMessage33_ConstructChat, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 Session_SendToUnmutedPlayers(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00770C50, game::exe::fn::network::BSP_Session_SendToUnmutedPlayers, self, {a1, a2, a3, a4}); }
inline s32 Session_SendToTeamUnmuted(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00770D40, game::exe::fn::network::BSP_Session_SendToTeamUnmuted, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage18_BuildSubScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_007710E0, game::exe::fn::network::BSP_SessionMessage18_BuildSubScene, self, {a1, a2}); }
inline s32 SessionMessage09_BuildSceneIndex(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00771190, game::exe::fn::network::BSP_SessionMessage09_BuildSceneIndex, self, {a1, a2, a3, a4}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, game::exe::fn::network::BSP_Session_RequestPlayerReady, self, {a1, a2, a3}); }
inline s32 Session_HostRelayChat(Word self, Word a1) { return callVia<s32>(k3_00772020, game::exe::fn::network::BSP_Session_HostRelayChat, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers, self); }
}
}
