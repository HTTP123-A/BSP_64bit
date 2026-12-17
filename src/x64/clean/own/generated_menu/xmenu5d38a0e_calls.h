// xmenu5d38a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5d38a0e_types.h"

namespace game::xmenu5d38a0e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_MultiMainMenuScreen = game::exe::var::rdata::rdata_CF2708;   // table of functions
constexpr u32 kTable_MultiMainMenuScreen_ = game::exe::var::rdata::rdata_CF26F4;   // table of functions
constexpr u32 kTable_MultiMainMenuScreen__ = game::exe::var::rdata::rdata_CF26D4;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_multi_player_title = game::exe::var::text::FE_multi_player_title;   // "FE.multi_player_title"
constexpr u32 kText_FE_multi_ranked_title = game::exe::var::text::FE_multi_ranked_title;   // "FE.multi_ranked_title"
constexpr u32 kText_GUI_pause_multi = game::exe::var::text::GUI_pause_multi;   // "GUI_pause_multi"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline u8& g_E08701 = global<u8>(game::exe::var::data::data_E08701);
inline u8& g_E08718 = global<u8>(game::exe::var::data::data_E08718);
inline u8& g_E08720 = global<u8>(game::exe::var::data::data_E08720);
inline s32* const table_E0896C = &global<s32>(game::exe::var::data::help);
inline s32* const table_E08980 = &global<s32>(game::exe::var::data::data_E08980);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E1956C = global<s32>(game::exe::var::data::data_E1956C);
inline s32& g_E19610 = global<s32>(game::exe::var::menu::modeResetValue);
inline Ref<Object_7>& g_E198AC = global<Ref<Object_7>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_16>& g_F8A2FC = global<Ref<Object_16>>(game::exe::var::networkSession);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return callVia<s32>(k3_00A9C990, game::exe::fn::listbox::rowData, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_10* NativeString_FromInt(Word self, Word a1) { return callVia<Object_10*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline Object_6* LinkedList_NthNode(Word self, Word a1) { return callVia<Object_6*>(k3_004BE940, game::exe::fn::other::BSP_LinkedList_NthNode, self, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::frontEndFrame::setTitle, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MultiMainMenuScreen_SetButtonsVisible(Word self, Word a1) { return callVia<s32>(k3_005E6B10, game::exe::fn::hud::BSP_MultiMainMenuScreen_SetButtonsVisible, self, {a1}); }
inline s32 MultiMainMenu_OpenFriends() { return callVia<s32>(k3_005E6C70, game::exe::fn::hud::BSP_MultiMainMenu_OpenFriends, 0); }
inline s32 MultiMainMenu_StartHosting() { return callVia<s32>(k3_005E6F00, game::exe::fn::hud::BSP_MultiMainMenu_StartHosting, 0); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, game::exe::fn::hud::BSP_GuiScroller_EndThumbDrag, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
}
}
