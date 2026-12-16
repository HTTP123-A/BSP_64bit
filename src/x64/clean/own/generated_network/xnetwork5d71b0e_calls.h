// xnetwork5d71b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d71b0e_types.h"

namespace game::xnetwork5d71b0e {
constexpr u32 kFunction_PromptResult_AcceptSlotSwap = 0x5D57F0;
constexpr u32 kFunction_PromptResult_KickPlayer = 0x5D5690;
constexpr u32 kText_FE_multi_lobby_kickplayerconfirm = 0xCF2160;   // "FE.multi_lobby_kickplayerconfirm"
constexpr u32 kText_FE_multi_lobby_swapslotrefused = 0xCF21A0;   // "FE.multi_lobby_swapslotrefused"
constexpr u32 kText_FE_multi_lobby_wantswapslot = 0xCF2184;   // "FE.multi_lobby_wantswapslot"
constexpr u32 kText_globals_some_clients_incompatible = 0xCF20A8;   // "globals.some_clients_incompatible"
constexpr u32 kText_player_name_Text = 0xCF2108;   // "player_name_Text"
inline s32& g_E08958 = global<s32>(0xE08958);
inline Ref<MultiGameLobby>& g_E0895C = global<Ref<MultiGameLobby>>(0xE0895C);
inline s32& g_E08960 = global<s32>(0xE08960);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline Ref<MenuRecords>& g_E19594 = global<Ref<MenuRecords>>(0xE19594);
inline float* const table_E1959C = &global<float>(0xE1959C);
inline String& g_E195BC = global<String>(0xE195BC);
inline String& g_E195C4 = global<String>(0xE195C4);
inline String& g_E195CC = global<String>(0xE195CC);
inline String& g_E195D4 = global<String>(0xE195D4);
inline s32& g_E19614 = global<s32>(0xE19614);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_8>& g_F8A2FC = global<Ref<Object_8>>(0xF8A2FC);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, 0xAA83F0, self); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline bool Game_ParticipantSideHasRoom(Word self, Word a1) { return callVia<bool>(k3_004BB850, 0x4BB850, self, {a1}); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, 0x4C8950, self, {a1}); }
inline bool TacticalLibrary_IsMapUnlocked(Word self, Word a1, Word a2) { return callVia<bool>(k3_0050FD10, 0x50FD10, self, {a1, a2}); }
inline s32 FrontEndPrompt_FocusFirstNavigation(Word self) { return call<s32>(0x530670, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return call<s32>(0x530C20, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, 0x5CFB80, self); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, 0x5D5160, self); }
inline bool Lobby_CountUnreadyPlayers() { return call<bool>(0x5D5260, 0); }
inline s32 MultiGameLobbyScreen_RefreshLocalReady(Word self) { return callVia<s32>(k3_005D5790, 0x5D5790, self); }
inline bool MultiGameLobby_SlotsMeetContentMasks() { return callVia<bool>(k3_005D6BA0, 0x5D6BA0, 0); }
inline s32 Session_DismissLoadPrompt() { return callVia<s32>(k3_005D6CD0, 0x5D6CD0, 0); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, 0x5D7070, self); }
inline s32 function_5D8650() { return callVia<s32>(k3_005D8650, 0x5D8650, 0); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, 0x688C70, self); }
inline s32 Session_CollectIncompatibleClients(Word self) { return callVia<s32>(k3_0076F360, 0x76F360, self); }
inline s32 Session_SwapSlotRefuse(Word self, Word a1, Word a2) { return call<s32>(0x771CC0, self, {a1, a2}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, 0x771DD0, self, {a1, a2, a3}); }
}
}
