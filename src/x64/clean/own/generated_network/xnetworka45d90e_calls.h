// xnetworka45d90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka45d90e_types.h"

namespace game::xnetworka45d90e {
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(game::exe::var::theGame);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 function_A44E20_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::network::fn_A44E20, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_009934D0, game::exe::fn::network::BSP_XLiveStatRecord_CopyConstruct, self, {a1}); }
inline Object_26* cNetworkClient_RemoveRemotePlayer(Word self, Word a1) { return callVia<Object_26*>(k3_00A39F00, game::exe::fn::network::BSP_cNetworkClient_RemoveRemotePlayer, self, {a1}); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 VoiceChangeMessage_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A42FB0, game::exe::fn::sound::BSP_VoiceChangeMessage_Construct, self, {a1, a2, a3}); }
inline s32 function_A443E0(Word self, Word a1) { return callVia<s32>(k3_00A443E0, game::exe::fn::network::fn_A443E0, self, {a1}); }
inline s32 function_A45150(Word self, Word a1) { return callVia<s32>(k3_00A45150, game::exe::fn::other::fn_A45150, self, {a1}); }
inline Object_13* function_A45620(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00A45620, game::exe::fn::network::fn_A45620, self, {a1, a2, a3}); }
inline Object_18* function_A456D0(Word a1, Word a2, Word a3) { return callVia<Object_18*>(k3_00A456D0, game::exe::fn::network::fn_A456D0, 0, {a1, a2, a3}); }
inline s32 XLiveSystem_RefreshFriends(Word self) { return callVia<s32>(k3_00A45C60, game::exe::fn::network::BSP_XLiveSystem_RefreshFriends, self); }
inline s32 function_A45DA0(Word self, Word a1) { return callVia<s32>(k3_00A45DA0, game::exe::fn::other::fn_A45DA0, self, {a1}); }
inline s32 function_A45E70(Word self, Word a1) { return callVia<s32>(k3_00A45E70, game::exe::fn::network::fn_A45E70, self, {a1}); }
inline s32 function_A46010(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A46010, game::exe::fn::network::fn_A46010, self, {a1, a2, a3, a4}); }
inline s32 XLiveSystem_SendLocalVoice(Word self) { return callVia<s32>(k3_00A46330, game::exe::fn::sound::BSP_XLiveSystem_SendLocalVoice, self); }
inline s32 XLiveVoice_GetLocalChatData(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49000, game::exe::fn::sound::BSP_XLiveVoice_GetLocalChatData, self, {a1, a2, a3}); }
inline s32 XLiveVoice_IsLocalTalking(Word self) { return callVia<s32>(k3_00A49220, game::exe::fn::sound::BSP_XLiveVoice_IsLocalTalking, self); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, game::exe::fn::sound::BSP_XLiveVoice_Shutdown, self); }
inline s32 XLiveVoice_Initialize(Word self) { return callVia<s32>(k3_00A493C0, game::exe::fn::sound::BSP_XLiveVoice_Initialize, self); }
inline s32 XLiveVoice_Update(Word self) { return callVia<s32>(k3_00A49530, game::exe::fn::sound::BSP_XLiveVoice_Update, self); }
inline Object_26* XLiveSession_RemoveRemotePlayer(Word self, Word a1) { return callVia<Object_26*>(k3_00A4B180, game::exe::fn::network::BSP_XLiveSession_RemoveRemotePlayer, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 function_42A380(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0042A380, game::exe::fn::weapons::fn_42A380, self, {a1, a2, a3, a4}); }
inline Object_22* function_4C1F50() { return callVia<Object_22*>(k3_004C1F50, game::exe::fn::other::fn_4C1F50, 0); }
inline Object_24* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_24*>(k3_004C6090, game::exe::fn::network::fn_4C6090, 0, {a1, a2, a3}); }
inline s32 function_4CF800(Word self, Word a1) { return callVia<s32>(k3_004CF800, game::exe::fn::other::fn_4CF800, self, {a1}); }
inline s32 LegacySboStringPair_Construct(Word self, Word a1) { return callVia<s32>(k3_00588640, game::exe::fn::other::BSP_LegacySboStringPair_Construct_00588640, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
inline s32 STL_List_ClearStrings(Word self) { return callVia<s32>(k3_00688780, game::exe::fn::other::STL_List_ClearStrings_00688780, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 Session_SendLocalVoice(Word self, Word a1, Word a2) { return callVia<s32>(k3_00774E30, game::exe::fn::sound::BSP_Session_SendLocalVoice, self, {a1, a2}); }
}
}
