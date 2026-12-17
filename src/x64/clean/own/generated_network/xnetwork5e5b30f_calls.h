// xnetwork5e5b30f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5e5b30f_types.h"

namespace game::xnetwork5e5b30f {
constexpr u32 kText_FE_multi_lobby_change_ai = game::exe::var::text::FE_multi_lobby_change_ai;   // "FE.multi_lobby_change_ai"
constexpr u32 kText_FE_multi_lobby_kickplayer_help = game::exe::var::text::FE_multi_lobby_kickplayer_help;   // "FE.multi_lobby_kickplayer_help"
constexpr u32 kText_FE_multi_lobby_swapslot_help = game::exe::var::text::FE_multi_lobby_swapslot_help;   // "FE.multi_lobby_swapslot_help"
constexpr u32 kText_FE_noseart = game::exe::var::text::FE_noseart;   // "FE.noseart"
constexpr u32 kText_FE_ready = game::exe::var::text::FE_ready;   // "FE.ready"
constexpr u32 kText_FE_settings = game::exe::var::text::FE_settings;   // "FE.settings"
constexpr u32 kText_FE_start = game::exe::var::text::FE_start;   // "FE.start"
constexpr u32 kText_FE_unlock = game::exe::var::text::FE_unlock;   // "FE.unlock"
constexpr u32 kText_globals_accept = game::exe::var::text::globals_accept;   // "globals.accept"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_cancel = game::exe::var::text::globals_cancel;   // "globals.cancel"
constexpr u32 kText_globals_change = game::exe::var::text::globals_change;   // "globals.change"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_globals_showgamercard = game::exe::var::text::globals_showgamercard;   // "globals.showgamercard"
inline s32& g_E08958 = global<s32>(game::exe::var::data::data_E08958);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline u32& g_E19564 = global<u32>(game::exe::var::menu::setModeValue);
inline u32& g_E19568 = global<u32>(game::exe::var::menu::setModeValue2);
inline s32& g_E19594 = global<s32>(game::exe::var::data::data_E19594);
inline float& g_E19598 = global<float>(game::exe::var::data::data_E19598);
inline u8& g_E1960A = global<u8>(game::exe::var::data::data_E1960A);
inline Ref<Object_16>& g_E19698 = global<Ref<Object_16>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_5>& g_E198AC = global<Ref<Object_5>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(game::exe::var::data::data_E1AED4);
inline Ref<Object_24>& g_F8A2FC = global<Ref<Object_24>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(game::exe::var::inputDevices);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D440, game::exe::fn::network::showGamerCard, 0, {a1, a2, a3}); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline Object_11* GuiWidget_GetSize(Word self) { return callVia<Object_11*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline Object_15* function_427AE0(Word self, Word a1) { return callVia<Object_15*>(k3_00427AE0, game::exe::fn::menu::fn_427AE0, self, {a1}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return callVia<bool>(k3_004B44F0, game::exe::fn::other::BSP_XenonSystemManager_IsSignedIntoLive, self); }
inline bool NetworkSession_CountsMissionStart(Word self) { return callVia<bool>(k3_004B6260, game::exe::fn::script::BSP_NetworkSession_CountsMissionStart, self); }
inline Object_23* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return callVia<Object_23*>(k3_004BA6D0, game::exe::fn::menu::device, self, {a1, a2}); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, game::exe::fn::menu::setGameMode, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, game::exe::fn::hud::BSP_Game_SetCommandLineText, self, {a1}); }
inline s32 Game_RequestMissionReload(Word self) { return callVia<s32>(k3_004D7940, game::exe::fn::script::BSP_Game_RequestMissionReload, self); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<u8>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, game::exe::fn::other::BSP_MultiChatScreen_ClearLogs, self); }
inline bool MultiChatScreen_RebuildMessageRows(Word self, Word a1, Word a2) { return callVia<bool>(k3_005D0C60, game::exe::fn::other::BSP_MultiChatScreen_RebuildMessageRows, self, {a1, a2}); }
inline s32 MultiChatScreen_SetChatMode(Word self, Word a1) { return callVia<s32>(k3_005D11F0, game::exe::fn::other::BSP_MultiChatScreen_SetChatMode, self, {a1}); }
inline bool Game_IsStandardGameMode(Word self) { return callVia<bool>(k3_005D4A10, game::exe::fn::other::BSP_Game_IsStandardGameMode, self); }
inline MultiGameLobby* Game_GetLocalSlotRecord(Word self) { return callVia<MultiGameLobby*>(k3_005D5130, game::exe::fn::other::BSP_Game_GetLocalSlotRecord, self); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, game::exe::fn::network::fn_5D5160, self); }
inline u8 MultiLobby_IsLocalSlotValid() { return callVia<u8>(k3_005D51F0, game::exe::fn::network::BSP_MultiLobby_IsLocalSlotValid, 0); }
inline bool MultiLobby_IsLocalPlayerReady() { return callVia<bool>(k3_005D5220, game::exe::fn::network::BSP_MultiLobby_IsLocalPlayerReady, 0); }
inline bool Lobby_CountUnreadyPlayers() { return callVia<bool>(k3_005D5260, game::exe::fn::network::BSP_Lobby_CountUnreadyPlayers, 0); }
inline bool MultiGameLobby_IsSettingsOpen(Word self) { return callVia<bool>(k3_005D5490, game::exe::fn::network::BSP_MultiGameLobby_IsSettingsOpen, self); }
inline s32 MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<s32>(k3_005D5870, game::exe::fn::network::BSP_MultiGameLobbyScreen_SetEditable, self, {a1}); }
inline s32 MultiGameLobby_ApplySettings() { return callVia<s32>(k3_005D62B0, game::exe::fn::network::BSP_MultiGameLobby_ApplySettings, 0); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return callVia<s32>(k3_005D67E0, game::exe::fn::network::BSP_MultiGameLobby_SetFocus, self, {a1}); }
inline u8 MultiGameLobby_CheckClientCompatibility(Word self) { return callVia<u8>(k3_005D71B0, game::exe::fn::network::BSP_MultiGameLobby_CheckClientCompatibility, self); }
inline s32 MultiGameLobbyScreen_RefreshPlayerRows(Word self) { return callVia<s32>(k3_005D73A0, game::exe::fn::network::BSP_MultiGameLobbyScreen_RefreshPlayerRows, self); }
inline s32 MultiGameLobby_LeaveToMenu(Word self) { return callVia<s32>(k3_005D8410, game::exe::fn::hud::BSP_MultiGameLobby_LeaveToMenu, self); }
inline s32 MultiGameLobby_ConfirmKickPlayer(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ConfirmKickPlayer, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobbyScreen_StepSelectedSlotAi(Word self, Word a1, Word a2) { return callVia<s32>(k3_005D9660, game::exe::fn::network::BSP_MultiGameLobbyScreen_StepSelectedSlotAi, self, {a1, a2}); }
inline u64 MultiGameLobby_SelectedMapNumberMask(Word a1) { callVia<u32>(k3_005D9C50, game::exe::fn::network::BSP_MultiGameLobby_SelectedMapNumberMask, 0, {a1}); return bothWords(); }
inline s32 MultiGameLobby_RequestSelectedSlot(Word self) { return callVia<s32>(k3_005D9F50, game::exe::fn::network::BSP_MultiGameLobby_RequestSelectedSlot, self); }
inline s32 MultiGameLobby_ApplyLocalMap() { return callVia<s32>(k3_005D9F90, game::exe::fn::network::BSP_MultiGameLobby_ApplyLocalMap, 0); }
inline s32 MultiGameLobby_ConfirmLeave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ConfirmLeave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_ApplySelectedMap(Word self) { return callVia<s32>(k3_005DA530, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap, self); }
inline s32 MultiGameLobby_RefreshMapIfChanged(Word self) { return callVia<s32>(k3_005DECA0, game::exe::fn::network::BSP_MultiGameLobby_RefreshMapIfChanged, self); }
inline s32 MultiGameLobby_StepSetting(Word self, Word a1) { return callVia<s32>(k3_005E1CF0, game::exe::fn::network::BSP_MultiGameLobby_StepSetting, self, {a1}); }
inline s32 MultiGameLobbyScreen_RefreshSettingRows(Word self) { return callVia<s32>(k3_005E3580, game::exe::fn::network::BSP_MultiGameLobbyScreen_RefreshSettingRows, self); }
inline s32 MultiGameLobbyScreen_UpdatePlayersTitle(Word self) { return callVia<s32>(k3_005E4FC0, game::exe::fn::network::BSP_MultiGameLobbyScreen_UpdatePlayersTitle, self); }
inline s32 GuiScroller_SyncThumbPosition(Word self) { return callVia<s32>(k3_00683440, game::exe::fn::hud::BSP_GuiScroller_SyncThumbPosition, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 MetricsSystem_ReportMissionStart(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_MetricsSystem_ReportMissionStart, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_AllPeersSceneChecked(Word self) { return callVia<s32>(k3_0076F400, game::exe::fn::network::BSP_Session_AllPeersSceneChecked, self); }
}
}
