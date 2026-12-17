// xnetwork5d71b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d71b0e_types.h"

namespace game::xnetwork5d71b0e {
constexpr u32 kFunction_PromptResult_AcceptSlotSwap = game::exe::fn::other::BSP_PromptResult_AcceptSlotSwap;
constexpr u32 kFunction_PromptResult_KickPlayer = game::exe::fn::other::BSP_PromptResult_KickPlayer;
constexpr u32 kText_FE_multi_lobby_kickplayerconfirm = game::exe::var::text::FE_multi_lobby_kickplayerconfirm;   // "FE.multi_lobby_kickplayerconfirm"
constexpr u32 kText_FE_multi_lobby_swapslotrefused = game::exe::var::text::FE_multi_lobby_swapslotrefused;   // "FE.multi_lobby_swapslotrefused"
constexpr u32 kText_FE_multi_lobby_wantswapslot = game::exe::var::text::FE_multi_lobby_wantswapslot;   // "FE.multi_lobby_wantswapslot"
constexpr u32 kText_globals_some_clients_incompatible = game::exe::var::text::globals_some_clients_incompatible;   // "globals.some_clients_incompatible"
constexpr u32 kText_player_name_Text = game::exe::var::text::player_name_Text;   // "player_name_Text"
inline s32& g_E08958 = global<s32>(game::exe::var::data::data_E08958);
inline Ref<MultiGameLobby>& g_E0895C = global<Ref<MultiGameLobby>>(game::exe::var::data::data_E0895C);
inline s32& g_E08960 = global<s32>(game::exe::var::data::data_E08960);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline Ref<MenuRecords>& g_E19594 = global<Ref<MenuRecords>>(game::exe::var::data::data_E19594);
inline float* const table_E1959C = &global<float>(game::exe::var::data::data_E1959C);
inline String& g_E195BC = global<String>(game::exe::var::data::data_E195BC);
inline String& g_E195C4 = global<String>(game::exe::var::data::data_E195C4);
inline String& g_E195CC = global<String>(game::exe::var::data::data_E195CC);
inline String& g_E195D4 = global<String>(game::exe::var::data::data_E195D4);
inline s32& g_E19614 = global<s32>(game::exe::var::menu::modeResetValue2);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_8>& g_F8A2FC = global<Ref<Object_8>>(game::exe::var::networkSession);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline bool Game_ParticipantSideHasRoom(Word self, Word a1) { return callVia<bool>(k3_004BB850, game::exe::fn::other::BSP_Game_ParticipantSideHasRoom, self, {a1}); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, game::exe::fn::hud::BSP_Game_SetCommandLineText, self, {a1}); }
inline bool TacticalLibrary_IsMapUnlocked(Word self, Word a1, Word a2) { return callVia<bool>(k3_0050FD10, game::exe::fn::other::BSP_TacticalLibrary_IsMapUnlocked, self, {a1, a2}); }
inline s32 FrontEndPrompt_FocusFirstNavigation(Word self) { return callVia<s32>(k3_00530670, game::exe::fn::frontEndPrompt::focusFirstNavigation, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, game::exe::fn::other::BSP_MultiChatScreen_ClearLogs, self); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, game::exe::fn::network::fn_5D5160, self); }
inline bool Lobby_CountUnreadyPlayers() { return callVia<bool>(k3_005D5260, game::exe::fn::network::BSP_Lobby_CountUnreadyPlayers, 0); }
inline s32 MultiGameLobbyScreen_RefreshLocalReady(Word self) { return callVia<s32>(k3_005D5790, game::exe::fn::network::BSP_MultiGameLobbyScreen_RefreshLocalReady, self); }
inline bool MultiGameLobby_SlotsMeetContentMasks() { return callVia<bool>(k3_005D6BA0, game::exe::fn::network::BSP_MultiGameLobby_SlotsMeetContentMasks, 0); }
inline s32 Session_DismissLoadPrompt() { return callVia<s32>(k3_005D6CD0, game::exe::fn::network::BSP_Session_DismissLoadPrompt, 0); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, game::exe::fn::hud::BSP_MenuRecords_FindForEntryKind, self); }
inline s32 function_5D8650() { return callVia<s32>(k3_005D8650, game::exe::fn::network::fn_5D8650, 0); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
inline s32 Session_CollectIncompatibleClients(Word self) { return callVia<s32>(k3_0076F360, game::exe::fn::network::BSP_Session_CollectIncompatibleClients, self); }
inline s32 Session_SwapSlotRefuse(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771CC0, game::exe::fn::network::BSP_Session_SwapSlotRefuse, self, {a1, a2}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, game::exe::fn::network::BSP_Session_RequestPlayerReady, self, {a1, a2, a3}); }
}
}
