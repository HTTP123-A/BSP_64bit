// xnetwork5d92b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d92b0e_types.h"

namespace game::xnetwork5d92b0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Players_Listbox = game::exe::var::text::Players_Listbox;   // "Players_Listbox"
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline s32& g_E08958 = global<s32>(game::exe::var::data::data_E08958);
inline Ref<GuiListbox>& g_E188A8 = global<Ref<GuiListbox>>(game::exe::var::theGame);
inline float& g_E19598 = global<float>(game::exe::var::data::data_E19598);
inline float* const table_E1959C = &global<float>(game::exe::var::data::data_E1959C);
inline String& g_E195BC = global<String>(game::exe::var::data::data_E195BC);
inline String& g_E195C4 = global<String>(game::exe::var::data::data_E195C4);
inline Ref<Object_22>& g_E19698 = global<Ref<Object_22>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_19>& g_E198AC = global<Ref<Object_19>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<Object_13>& g_F8A2FC = global<Ref<Object_13>>(game::exe::var::networkSession);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline SoundRequestQueue* GuiListbox_GetSelectedIndex(Word self) { return callVia<SoundRequestQueue*>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_ResetScreens(Word self) { return callVia<s32>(k3_00AA0F70, game::exe::fn::guiManager::resetScreens, self); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF83F1(Word a1) { return callVia<s32>(k3_00BF83F1, game::exe::fn::other::fn_BF83F1, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, self, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline GuiListbox* SoundRequestQueue_GetSingleton(Word self) { return callVia<GuiListbox*>(k3_004C1B90, game::exe::fn::sound::requests, self); }
inline s32 TacticalLibraryScreen_SetMapsAvailable(Word self, Word a1) { return callVia<s32>(k3_004FBE90, game::exe::fn::other::BSP_TacticalLibraryScreen_SetMapsAvailable, self, {a1}); }
inline bool TacticalLibrary_CountAvailableMaps(Word self, Word a1, Word a2) { return callVia<bool>(k3_004FD3A0, game::exe::fn::other::BSP_TacticalLibrary_CountAvailableMaps, self, {a1, a2}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return callVia<s32>(k3_00532A20, game::exe::fn::menu::dismissPrompt, self, {a1}); }
inline bool Game_IsStandardGameMode(Word self) { return callVia<bool>(k3_005D4A10, game::exe::fn::other::BSP_Game_IsStandardGameMode, self); }
inline s32 MultiGameLobby_ResetSlotsOnEnter() { return callVia<s32>(k3_005D5340, game::exe::fn::network::BSP_MultiGameLobby_ResetSlotsOnEnter, 0); }
inline MultiGameLobby* MultiGameLobby_SelectedPlayerSlot(Word self) { return callVia<MultiGameLobby*>(k3_005D63A0, game::exe::fn::network::BSP_MultiGameLobby_SelectedPlayerSlot, self); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return callVia<s32>(k3_005D67E0, game::exe::fn::network::BSP_MultiGameLobby_SetFocus, self, {a1}); }
inline s32 MultiGameLobbyScreen_RefreshMapAvailabilityIcon(Word self) { return callVia<s32>(k3_005D6C10, game::exe::fn::hud::BSP_MultiGameLobbyScreen_RefreshMapAvailabilityI, self); }
inline s32 MultiGameLobby_LeaveToMenu(Word self) { return callVia<s32>(k3_005D8410, game::exe::fn::hud::BSP_MultiGameLobby_LeaveToMenu, self); }
inline s32 MultiGameLobby_ConfirmKickPlayer(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ConfirmKickPlayer, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_24* function_5D8650() { return callVia<Object_24*>(k3_005D8650, game::exe::fn::network::fn_5D8650, 0); }
inline GuiListbox* MultiGameLobby_OnPlayerRowActivate(Word self) { return callVia<GuiListbox*>(k3_005D8700, game::exe::fn::network::BSP_MultiGameLobby_OnPlayerRowActivate, self); }
inline s32 MultiGameLobbyScreen_DeleteRowObjects(Word self) { return callVia<s32>(k3_005D8A70, game::exe::fn::network::BSP_MultiGameLobbyScreen_DeleteRowObjects, self); }
inline bool MultiGameLobby_IsLocalMapAvailable() { return callVia<bool>(k3_005D8B30, game::exe::fn::network::BSP_MultiGameLobby_IsLocalMapAvailable, 0); }
inline s32 MultiGameLobby_SelectMapByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_005D92B0, game::exe::fn::network::BSP_MultiGameLobby_SelectMapByName, self, {a1, a2}); }
inline s32 MultiGameLobby_RefreshMapAvailability(Word self) { return callVia<s32>(k3_005D98E0, game::exe::fn::network::BSP_MultiGameLobby_RefreshMapAvailability, self); }
inline s32 MultiGameLobby_CloseGame(Word self) { return callVia<s32>(k3_005D9EF0, game::exe::fn::network::BSP_MultiGameLobby_CloseGame, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 Session_SetSlotAiSkillLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CC40, game::exe::fn::network::BSP_Session_SetSlotAiSkillLevel, self, {a1, a2}); }
inline s32 Session_RequestSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_007718F0, game::exe::fn::network::BSP_Session_RequestSelectPlayer, self, {a1, a2}); }
inline s32 Session_SwapSlotRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771990, game::exe::fn::network::BSP_Session_SwapSlotRequest, self, {a1, a2}); }
inline s32 Session_RequestSlotAiEnable(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771E80, game::exe::fn::network::BSP_Session_RequestSlotAiEnable, self, {a1, a2}); }
inline s32 Session_BroadcastGameClosed(Word self, Word a1) { return callVia<s32>(k3_007728B0, game::exe::fn::network::BSP_Session_BroadcastGameClosed, self, {a1}); }
}
}
