// xnetworka45d90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka45d90e_types.h"

namespace game::xnetworka45d90e {
constexpr u32 kText_bL = 0xCE7608;   // "`bL"
inline Ref<Object_26>& g_E188A8 = global<Ref<Object_26>>(0xE188A8);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(0xE198B4);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 function_A44E20_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0xA44E20, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_009934D0, 0x9934D0, self, {a1}); }
inline Object_26* cNetworkClient_RemoveRemotePlayer(Word self, Word a1) { return callVia<Object_26*>(k3_00A39F00, 0xA39F00, self, {a1}); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 VoiceChangeMessage_Construct(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA42FB0, self, {a1, a2, a3}); }
inline s32 function_A443E0(Word self, Word a1) { return callVia<s32>(k3_00A443E0, 0xA443E0, self, {a1}); }
inline s32 function_A45150(Word self, Word a1) { return call<s32>(0xA45150, self, {a1}); }
inline Object_13* function_A45620(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00A45620, 0xA45620, self, {a1, a2, a3}); }
inline Object_18* function_A456D0(Word a1, Word a2, Word a3) { return callVia<Object_18*>(k3_00A456D0, 0xA456D0, 0, {a1, a2, a3}); }
inline s32 XLiveSystem_RefreshFriends(Word self) { return callVia<s32>(k3_00A45C60, 0xA45C60, self); }
inline s32 function_A45DA0(Word self, Word a1) { return call<s32>(0xA45DA0, self, {a1}); }
inline s32 function_A45E70(Word self, Word a1) { return callVia<s32>(k3_00A45E70, 0xA45E70, self, {a1}); }
inline s32 function_A46010(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A46010, 0xA46010, self, {a1, a2, a3, a4}); }
inline s32 XLiveSystem_SendLocalVoice(Word self) { return call<s32>(0xA46330, self); }
inline s32 XLiveVoice_GetLocalChatData(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA49000, self, {a1, a2, a3}); }
inline s32 XLiveVoice_IsLocalTalking(Word self) { return callVia<s32>(k3_00A49220, 0xA49220, self); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, 0xA49270, self); }
inline s32 XLiveVoice_Initialize(Word self) { return callVia<s32>(k3_00A493C0, 0xA493C0, self); }
inline s32 XLiveVoice_Update(Word self) { return callVia<s32>(k3_00A49530, 0xA49530, self); }
inline Object_26* XLiveSession_RemoveRemotePlayer(Word self, Word a1) { return callVia<Object_26*>(k3_00A4B180, 0xA4B180, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 function_42A380(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0042A380, 0x42A380, self, {a1, a2, a3, a4}); }
inline Object_22* function_4C1F50() { return call<Object_22*>(0x4C1F50, 0); }
inline Object_24* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_24*>(k3_004C6090, 0x4C6090, 0, {a1, a2, a3}); }
inline s32 function_4CF800(Word self, Word a1) { return call<s32>(0x4CF800, self, {a1}); }
inline s32 LegacySboStringPair_Construct(Word self, Word a1) { return callVia<s32>(k3_00588640, 0x588640, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
inline s32 STL_List_ClearStrings(Word self) { return call<s32>(0x688780, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 Session_SendLocalVoice(Word self, Word a1, Word a2) { return call<s32>(0x774E30, self, {a1, a2}); }
}
}
