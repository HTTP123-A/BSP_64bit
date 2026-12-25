// xmenu603120e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu603120e_types.h"

namespace game::xmenu603120e {
constexpr u32 kFunction_PromptResult_QuitMission = game::exe::fn::script::BSP_PromptResult_QuitMission;
constexpr u32 kFunction_PromptResult_RestartFromStart = game::exe::fn::other::BSP_PromptResult_RestartFromStart;
constexpr u32 kFunction_PromptResult_SetQuitFlag = game::exe::fn::other::BSP_PromptResult_SetQuitFlag_005fc640;
constexpr u32 kText_Background_Icon = game::exe::var::text::Background_Icon;   // "Background_Icon"
constexpr u32 kText_GUI_pause_cheat = game::exe::var::text::GUI_pause_cheat;   // "GUI_pause_cheat"
constexpr u32 kText_MainListbox_Text = game::exe::var::text::MainListbox_Text;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_PleaseWait = game::exe::var::text::PleaseWait;   // "_PleaseWait"
constexpr u32 kText_felki_bal_Icon = game::exe::var::text::felki_bal_Icon;   // "felki_bal_Icon"
constexpr u32 kText_felki_jobb_Icon = game::exe::var::text::felki_jobb_Icon;   // "felki_jobb_Icon"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_exitprogram_globals_areyousure = game::exe::var::rdata::rdata_CF40E8;   // "globals.exitprogram|.\n|globals.areyousure"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_quit_FE_xbox_ingame_quitting_glo = game::exe::var::rdata::rdata_CF4114;   // "globals.quit|.\n|FE_xbox.ingame_quitting|.\n|globals.areyousure"
constexpr u32 kText_globals_restartmission_FE_xbox_ingame_qu = game::exe::var::rdata::rdata_CF4158;   // "globals.restartmission|.\n|FE_xbox.ingame_quitting|.\n|globals.areyousure"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_ingame_paused = game::exe::var::text::ingame_paused;   // "ingame.paused"
inline s32& g_E08C40 = global<s32>(game::exe::var::data::data_E08C40);
inline s32& g_E08C44 = global<s32>(game::exe::var::data::data_E08C44);
inline s32& g_E08C48 = global<s32>(game::exe::var::data::data_E08C48);
inline s32& g_E08C4C = global<s32>(game::exe::var::data::data_E08C4C);
inline s32& g_E08C50 = global<s32>(game::exe::var::data::data_E08C50);
inline s32& g_E08C54 = global<s32>(game::exe::var::data::data_E08C54);
inline s32& g_E08C58 = global<s32>(game::exe::var::data::data_E08C58);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_41>& g_E18D48 = global<Ref<Object_41>>(game::exe::var::moviePlayer);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline s32& g_E19660 = global<s32>(game::exe::var::data::data_E19660);
inline Ref<Object_40>& g_E19698 = global<Ref<Object_40>>(game::exe::var::menu::pleaseWait);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_27>& g_E198B8 = global<Ref<Object_27>>(game::exe::var::menus::options);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(game::exe::var::view);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_ClearItems(Word self) { return callVia<s32>(k3_00A9BF90, game::exe::fn::hud::BSP_GuiListbox_ClearItems, self); }
inline s32 GuiListControl_SetItemVisible(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9C380, game::exe::fn::hud::BSP_GuiListControl_SetItemVisible, self, {a1, a2}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiListbox_RebuildPage(Word self) { return callVia<s32>(k3_00A9D870, game::exe::fn::hud::BSP_GuiListbox_RebuildPage, self); }
inline s32 GuiManager_UpdatePageList(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AA3F70, game::exe::fn::hud::BSP_GuiManager_UpdatePageList, self, {a1, a2, a3, a4, a5}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiText*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 function_4B7DE0(Word self) { return callVia<s32>(k3_004B7DE0, game::exe::fn::other::fn_4B7DE0, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline bool Game_TryBeginRenderFrame(Word self) { return callVia<bool>(k3_004C6C30, game::exe::fn::render::BSP_Game_TryBeginRenderFrame, self); }
inline s32 FrontEndFrame_SelectDefault() { return callVia<s32>(k3_004C9680, game::exe::fn::pause::leave, 0); }
inline s32 Game_FinishRenderFrame(Word self) { return callVia<s32>(k3_004CA1F0, game::exe::fn::render::BSP_Game_FinishRenderFrame, self); }
inline s32 Game_Render(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_Game_Render, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline OptionsMenu* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<OptionsMenu*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 function_4D35D0(Word self, Word a1) { return callVia<s32>(k3_004D35D0, game::exe::fn::menu::copyPageList, self, {a1}); }
inline Object_21* PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<Object_21*>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline Object_12* AwardTracker_GetSingleton(Word self) { return callVia<Object_12*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 HudOrderScreen_Close(Word self) { return callVia<s32>(k3_005F9520, game::exe::fn::hud::BSP_HudOrderScreen_Close, self); }
inline Object_29* function_5FD220(Word self, Word a1, Word a2) { return callVia<Object_29*>(k3_005FD220, game::exe::fn::menu::fn_5FD220, self, {a1, a2}); }
inline s32 HudPauseScreen_Resume(Word self) { return callVia<s32>(k3_005FD440, game::exe::fn::mission::closePauseMenu, self); }
inline s32 HudPauseScreen_ShowPage(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FD890, game::exe::fn::hud::closeScreenD8, self, {a1, a2}); }
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, game::exe::fn::menu::fn_5FE8B0, self, {a1}); }
inline s32 HudPauseScreen_BuildHintList(Word self) { return callVia<s32>(k3_00601200, game::exe::fn::hud::BSP_HudPauseScreen_BuildHintList, self); }
inline s32 HudPauseScreen_UpdateHints(Word self) { return callVia<s32>(k3_006037D0, game::exe::fn::hud::BSP_HudPauseScreen_UpdateHints, self); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline s32 HudShipScreen_CloseOrderMenu(Word self) { return callVia<s32>(k3_0064A2F0, game::exe::fn::ships::BSP_HudShipScreen_CloseOrderMenu, self); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline Object_27* OptionsMenu_Construct(Word self) { return callVia<Object_27*>(k3_00689800, game::exe::fn::hud::BSP_OptionsMenu_Construct, self); }
inline bool Objective_IsActive(Word self) { return callVia<bool>(k3_008DA130, game::exe::fn::script::BSP_Objective_IsActive, self); }
inline Object_17* function_8DA180(Word self) { return callVia<Object_17*>(k3_008DA180, game::exe::fn::menu::fn_8DA180, self); }
}
}
