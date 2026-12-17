// xnetwork5d57f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d57f0e_types.h"

namespace game::xnetwork5d57f0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_map_001_Icon = game::exe::var::text::map_001_Icon;   // "map_001_Icon"
constexpr u32 kText_settings_Group = game::exe::var::text::settings_Group;   // "settings_Group"
inline s32& g_E08958 = global<s32>(game::exe::var::data::data_E08958);
inline s32& g_E0895C = global<s32>(game::exe::var::data::data_E0895C);
inline s32& g_E08960 = global<s32>(game::exe::var::data::data_E08960);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline u32& g_E19564 = global<u32>(game::exe::var::menu::setModeValue);
inline u32& g_E19568 = global<u32>(game::exe::var::menu::setModeValue2);
inline Ref<Object_7>& g_E198AC = global<Ref<Object_7>>(game::exe::var::menus::main);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_Clear(Word self) { return callVia<s32>(k3_00A9CDC0, game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline s32 GuiListbox_ClearOtherTwo(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A9CDF0, game::exe::fn::hud::BSP_GuiListbox_ClearOtherTwo, self, edx_, {a1}); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, self, {a1, a2, a3}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, game::exe::fn::menu::setGameMode, self, {a1, a2}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline Object_23* ProfileHintsOwner_GetSingleton(Word self) { return callVia<Object_23*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline bool TacticalLibrary_CountAvailableMapsForSide(Word self, Word a1, Word a2) { return callVia<bool>(k3_004FD500, game::exe::fn::other::BSP_TacticalLibrary_CountAvailableMapsForSide, self, {a1, a2}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_Leave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return callVia<s32>(k3_00532A20, game::exe::fn::menu::dismissPrompt, self, {a1}); }
inline bool MultiGameLobby_IsSettingsOpen(Word self) { return callVia<bool>(k3_005D5490, game::exe::fn::network::BSP_MultiGameLobby_IsSettingsOpen, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, game::exe::fn::hud::BSP_GuiScroller_EndThumbDrag, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
inline s32 Session_BroadcastMultiSettings(Word self, Word a1) { return callVia<s32>(k3_0076C9C0, game::exe::fn::network::BSP_Session_BroadcastMultiSettings, self, {a1}); }
inline s32 Session_SwapSlotAccept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771AC0, game::exe::fn::network::BSP_Session_SwapSlotAccept, self, {a1, a2}); }
inline s32 Session_SwapSlotRefuse(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771CC0, game::exe::fn::network::BSP_Session_SwapSlotRefuse, self, {a1, a2}); }
inline s32 Session_BroadcastSceneIndex(Word self) { return callVia<s32>(k3_00772390, game::exe::fn::network::BSP_Session_BroadcastSceneIndex, self); }
inline s32 Session_BroadcastSubScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772430, game::exe::fn::network::BSP_Session_BroadcastSubScene, self, {a1, a2}); }
}
}
