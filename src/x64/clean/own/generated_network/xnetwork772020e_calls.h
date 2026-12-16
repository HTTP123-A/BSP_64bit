// xnetwork772020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork772020e_types.h"

namespace game::xnetwork772020e {
constexpr u32 kTable_LuaBinding = 0xD035B8;   // table of functions
constexpr u32 kTable_Session = 0xD03034;   // table of functions
constexpr u32 kTable_SessionMessage10 = 0xD03138;   // table of functions
constexpr u32 kTable_SessionMessage11 = 0xD0314C;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_Session_ = 0xD03160;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_13>& g_E198AC = global<Ref<Object_13>>(0xE198AC);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(0xE198C4);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(0xF8A2FC);
namespace exe {
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, 0x4C6890, self, {a1}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(0x515BC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudCounters_ApplyCounterRecord(Word self, Word ebx_, Word a1) { return callWith<s32>(0x52CF60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MultiChatScreen_AddMessageUnlessMuted(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_005D0770, 0x5D0770, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Session_DismissLoadPrompt() { return callVia<s32>(k3_005D6CD0, 0x5D6CD0, 0); }
inline s32 MultiGameLobby_OnLocalSlotChanged(Word self) { return callVia<s32>(k3_005D9D60, 0x5D9D60, self); }
inline s32 MultiGameLobby_OnSceneIndexReceived(Word self, Word ebx_) { return callWith<s32>(0x5E5AE0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage33_Destroy(Word self) { return callVia<s32>(k3_00765C50, 0x765C50, self); }
inline s32 SessionMessage24_Destroy(Word self) { return callVia<s32>(k3_00766150, 0x766150, self); }
inline s32 SessionMessage09_Destroy(Word self) { return callVia<s32>(k3_007662A0, 0x7662A0, self); }
inline SessionMessage* SessionMessage33_ConstructChat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<SessionMessage*>(k3_0076F8C0, 0x76F8C0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline s32 Session_SendToUnmutedPlayers(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00770C50, 0x770C50, self, {a1, a2, a3, a4}); }
inline s32 Session_SendToTeamUnmuted(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x770D40, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage18_BuildSubScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_007710E0, 0x7710E0, self, {a1, a2}); }
inline s32 SessionMessage09_BuildSceneIndex(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00771190, 0x771190, self, {a1, a2, a3, a4}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, 0x771DD0, self, {a1, a2, a3}); }
inline s32 Session_HostRelayChat(Word self, Word a1) { return call<s32>(0x772020, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, 0x7848F0, self); }
}
}
