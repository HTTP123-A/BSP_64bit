// xmenu5eca90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5eca90e_types.h"

namespace game::xmenu5eca90e {
constexpr u32 kFunction_FrontEnd_ReadActions_F1_F2_4A = game::exe::fn::other::BSP_FrontEnd_ReadActions_F1_F2_4A;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_HudObjectivesScreen = game::exe::var::rdata::objectivesScreenVtable;   // table of functions
constexpr u32 kTable_HudObjectivesScreen_ = game::exe::var::rdata::rdata_CF2D0C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_create = game::exe::var::text::FE_create;   // "FE.create"
constexpr u32 kText_GUI_objectives = game::exe::var::text::GUI_objectives;   // "GUI_objectives"
constexpr u32 kText_KisPocset_Icon = game::exe::var::text::KisPocset_Icon;   // "KisPocset_Icon"
constexpr u32 kText_ObjectiveNumbersTemplate_Text = game::exe::var::text::ObjectiveNumbersTemplate_Text;   // "ObjectiveNumbersTemplate_Text"
constexpr u32 kText_ObjectiveNumbers_Listbox = game::exe::var::text::ObjectiveNumbers_Listbox;   // "ObjectiveNumbers_Listbox"
constexpr u32 kText_Open_Group = game::exe::var::text::Open_Group;   // "Open_Group"
constexpr u32 kText_PrimaryNumbers_Text = game::exe::var::text::PrimaryNumbers_Text;   // "PrimaryNumbers_Text"
constexpr u32 kText_SecondaryNumbers_Text = game::exe::var::text::SecondaryNumbers_Text;   // "SecondaryNumbers_Text"
constexpr u32 kText_SelectedObjective_Text = game::exe::var::text::SelectedObjective_Text;   // "SelectedObjective_Text"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_change = game::exe::var::text::globals_change;   // "globals.change"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_obj_main_Icon = game::exe::var::text::obj_main_Icon;   // "obj_main_Icon"
constexpr u32 kText_obj_scale_Icon = game::exe::var::text::obj_scale_Icon;   // "obj_scale_Icon"
constexpr u32 kText_obj_text_bottom_Icon = game::exe::var::text::obj_text_bottom_Icon;   // "obj_text_bottom_Icon"
constexpr u32 kText_obj_text_top_Icon = game::exe::var::text::obj_text_top_Icon;   // "obj_text_top_Icon"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E19614 = global<s32>(game::exe::var::menu::modeResetValue2);
inline Ref<Object_11>& g_E198AC = global<Ref<Object_11>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(game::exe::var::networkSession);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, game::exe::fn::camera::BSP_GuiListbox_SetInputFilter, self, {a1}); }
inline u8* GuiListbox_SelectIndex(Word self, Word a1) { return callVia<u8*>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline u32 NativeString_Assign(Word self, Word a1) { return callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 AutoTest_Step(Word self, Word a1) { return callVia<u8>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D8B70, game::exe::fn::screens::openList, 0, {a1, a2, a3, a4}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 FrontEndScreens_SetLevel3Set(Word a1, Word a2) { return callVia<s32>(k3_004F8670, game::exe::fn::screens::showOnLevel3, 0, {a1, a2}); }
inline s32 HudCounters_HideAllA6(Word self) { return callVia<s32>(k3_005290D0, game::exe::fn::hud::BSP_HudCounters_HideAllA6, self); }
inline s32 HudCounters_RestoreHiddenA6(Word self) { return callVia<s32>(k3_00529350, game::exe::fn::hud::BSP_HudCounters_RestoreHiddenA6, self); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline u8 SessionFilter_ReadRankSetting(Word self) { return callVia<u8>(k3_00574050, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, self); }
inline s32 MultiMainMenu_RefreshOnlineState(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::hud::BSP_MultiMainMenu_RefreshOnlineState, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiModeSelector_BeginJoin(Word self) { return callVia<s32>(k3_005EAC60, game::exe::fn::other::BSP_MultiModeSelector_BeginJoin, self); }
inline s32 MultiModeSelectorScreen_RefreshServerInfo(Word self) { return callVia<s32>(k3_005EBDD0, game::exe::fn::other::BSP_MultiModeSelectorScreen_RefreshServerInfo, self); }
inline u8* MultiModeSelectorScreen_RefreshMapList(Word self) { return callVia<u8*>(k3_005EC250, game::exe::fn::other::BSP_MultiModeSelectorScreen_RefreshMapList, self); }
inline u8* MultiModeSelectorScreen_GoBack(Word self) { return callVia<u8*>(k3_005ECA90, game::exe::fn::other::BSP_MultiModeSelectorScreen_GoBack, self); }
inline s32 MultiModeSelectorScreen_StepOption(Word self, Word a1) { return callVia<s32>(k3_005ECBA0, game::exe::fn::other::BSP_MultiModeSelectorScreen_StepOption, self, {a1}); }
inline s32 HudObjectivesScreen_SetExpanded(Word self, Word a1) { return callVia<s32>(k3_005ED5D0, game::exe::fn::hudObjectivesScreen::setExpanded, self, {a1}); }
inline s32 HudObjectivesScreen_RefreshRows(Word self) { return callVia<s32>(k3_005EE520, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows, self); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, game::exe::fn::shared::fn_6529E0, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
}
}
