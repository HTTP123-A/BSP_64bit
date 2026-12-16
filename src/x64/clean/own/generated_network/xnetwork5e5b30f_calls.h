// xnetwork5e5b30f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5e5b30f_types.h"

namespace game::xnetwork5e5b30f {
constexpr u32 kText_FE_multi_lobby_change_ai = 0xCF25D8;   // "FE.multi_lobby_change_ai"
constexpr u32 kText_FE_multi_lobby_kickplayer_help = 0xCF25B8;   // "FE.multi_lobby_kickplayer_help"
constexpr u32 kText_FE_multi_lobby_swapslot_help = 0xCF2598;   // "FE.multi_lobby_swapslot_help"
constexpr u32 kText_FE_noseart = 0xCF2574;   // "FE.noseart"
constexpr u32 kText_FE_ready = 0xCF25F4;   // "FE.ready"
constexpr u32 kText_FE_settings = 0xCF258C;   // "FE.settings"
constexpr u32 kText_FE_start = 0xCF2600;   // "FE.start"
constexpr u32 kText_FE_unlock = 0xCF2580;   // "FE.unlock"
constexpr u32 kText_globals_accept = 0xCED4D4;   // "globals.accept"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_cancel = 0xCEBE80;   // "globals.cancel"
constexpr u32 kText_globals_change = 0xCEB410;   // "globals.change"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = 0xCEB3FC;   // "globals.scroll_menu"
constexpr u32 kText_globals_showgamercard = 0xCEEB80;   // "globals.showgamercard"
inline s32& g_E08958 = global<s32>(0xE08958);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline u32& g_E19564 = global<u32>(0xE19564);
inline u32& g_E19568 = global<u32>(0xE19568);
inline s32& g_E19594 = global<s32>(0xE19594);
inline float& g_E19598 = global<float>(0xE19598);
inline u8& g_E1960A = global<u8>(0xE1960A);
inline Ref<Object_16>& g_E19698 = global<Ref<Object_16>>(0xE19698);
inline Ref<Object_5>& g_E198AC = global<Ref<Object_5>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(0xE1AED4);
inline Ref<Object_24>& g_F8A2FC = global<Ref<Object_24>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return call<s32>(0xA4D440, 0, {a1, a2, a3}); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline Object_11* GuiWidget_GetSize(Word self) { return call<Object_11*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, 0xAA83F0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline Object_15* function_427AE0(Word self, Word a1) { return call<Object_15*>(0x427AE0, self, {a1}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return callVia<bool>(k3_004B44F0, 0x4B44F0, self); }
inline bool NetworkSession_CountsMissionStart(Word self) { return callVia<bool>(k3_004B6260, 0x4B6260, self); }
inline Object_23* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return call<Object_23*>(0x4BA6D0, self, {a1, a2}); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, 0x4BC890, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, 0x4C6890, self, {a1}); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, 0x4C8950, self, {a1}); }
inline s32 Game_RequestMissionReload(Word self) { return callVia<s32>(k3_004D7940, 0x4D7940, self); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<u8>(0x4D92B0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, 0x5CFB80, self); }
inline bool MultiChatScreen_RebuildMessageRows(Word self, Word a1, Word a2) { return callVia<bool>(k3_005D0C60, 0x5D0C60, self, {a1, a2}); }
inline s32 MultiChatScreen_SetChatMode(Word self, Word a1) { return callVia<s32>(k3_005D11F0, 0x5D11F0, self, {a1}); }
inline bool Game_IsStandardGameMode(Word self) { return call<bool>(0x5D4A10, self); }
inline MultiGameLobby* Game_GetLocalSlotRecord(Word self) { return callVia<MultiGameLobby*>(k3_005D5130, 0x5D5130, self); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, 0x5D5160, self); }
inline u8 MultiLobby_IsLocalSlotValid() { return callVia<u8>(k3_005D51F0, 0x5D51F0, 0); }
inline bool MultiLobby_IsLocalPlayerReady() { return callVia<bool>(k3_005D5220, 0x5D5220, 0); }
inline bool Lobby_CountUnreadyPlayers() { return call<bool>(0x5D5260, 0); }
inline bool MultiGameLobby_IsSettingsOpen(Word self) { return callVia<bool>(k3_005D5490, 0x5D5490, self); }
inline s32 MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<s32>(k3_005D5870, 0x5D5870, self, {a1}); }
inline s32 MultiGameLobby_ApplySettings() { return callVia<s32>(k3_005D62B0, 0x5D62B0, 0); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return call<s32>(0x5D67E0, self, {a1}); }
inline u8 MultiGameLobby_CheckClientCompatibility(Word self) { return callVia<u8>(k3_005D71B0, 0x5D71B0, self); }
inline s32 MultiGameLobbyScreen_RefreshPlayerRows(Word self) { return call<s32>(0x5D73A0, self); }
inline s32 MultiGameLobby_LeaveToMenu(Word self) { return callVia<s32>(k3_005D8410, 0x5D8410, self); }
inline s32 MultiGameLobby_ConfirmKickPlayer(Word self, Word ebx_) { return callWith<s32>(0x5D8530, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobbyScreen_StepSelectedSlotAi(Word self, Word a1, Word a2) { return callVia<s32>(k3_005D9660, 0x5D9660, self, {a1, a2}); }
inline u64 MultiGameLobby_SelectedMapNumberMask(Word a1) { callVia<u32>(k3_005D9C50, 0x5D9C50, 0, {a1}); return bothWords(); }
inline s32 MultiGameLobby_RequestSelectedSlot(Word self) { return call<s32>(0x5D9F50, self); }
inline s32 MultiGameLobby_ApplyLocalMap() { return callVia<s32>(k3_005D9F90, 0x5D9F90, 0); }
inline s32 MultiGameLobby_ConfirmLeave(Word self, Word ebx_) { return callWith<s32>(0x5DA210, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_ApplySelectedMap(Word self) { return call<s32>(0x5DA530, self); }
inline s32 MultiGameLobby_RefreshMapIfChanged(Word self) { return call<s32>(0x5DECA0, self); }
inline s32 MultiGameLobby_StepSetting(Word self, Word a1) { return call<s32>(0x5E1CF0, self, {a1}); }
inline s32 MultiGameLobbyScreen_RefreshSettingRows(Word self) { return call<s32>(0x5E3580, self); }
inline s32 MultiGameLobbyScreen_UpdatePlayersTitle(Word self) { return call<s32>(0x5E4FC0, self); }
inline s32 GuiScroller_SyncThumbPosition(Word self) { return callVia<s32>(k3_00683440, 0x683440, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 MetricsSystem_ReportMissionStart(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x753810, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_AllPeersSceneChecked(Word self) { return callVia<s32>(k3_0076F400, 0x76F400, self); }
}
}
