// xmenu5f1930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f1930e_types.h"

namespace game::xmenu5f1930e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_OptionsScreen = game::exe::var::rdata::rdata_CF3974;   // table of functions
constexpr u32 kTable_OptionsScreen_ = game::exe::var::rdata::rdata_CF3960;   // table of functions
constexpr u32 kTable_OptionsScreen__ = game::exe::var::rdata::rdata_CF3940;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_opt_title_control = game::exe::var::text::FE_opt_title_control;   // "FE.opt_title_control"
constexpr u32 kText_FE_opt_title_video = game::exe::var::text::FE_opt_title_video;   // "FE.opt_title_video"
constexpr u32 kText_Icon = game::exe::var::text::Icon;   // "_Icon"
constexpr u32 kText_MainListbox_Text = game::exe::var::text::MainListbox_Text;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_New_FrameBox = game::exe::var::text::New_FrameBox;   // "New_FrameBox"
constexpr u32 kText_New_Text = game::exe::var::text::New_Text;   // "New_Text"
constexpr u32 kText_Settings_Listbox = game::exe::var::text::Settings_Listbox;   // "Settings_Listbox"
constexpr u32 kText_SfxVolume_Sound = game::exe::var::text::SfxVolume_Sound;   // "SfxVolume_Sound"
constexpr u32 kText_SpeechVolume_Sound = game::exe::var::text::SpeechVolume_Sound;   // "SpeechVolume_Sound"
constexpr u32 kText__01_2f = game::exe::var::rdata::rdata_CF39E8;   // ".%01.2f"
constexpr u32 kText_arrow_left_Icon = game::exe::var::text::arrow_left_Icon;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = game::exe::var::text::arrow_right_Icon;   // "arrow_right_Icon"
constexpr u32 kText_d_X = game::exe::var::text::d_X;   // ".%d X"
constexpr u32 kText_dodgeListboxAutoControl_Group = game::exe::var::text::dodgeListboxAutoControl_Group;   // "dodgeListboxAutoControl_Group"
constexpr u32 kText_dx_d = game::exe::var::text::dx_d;   // ".%dx%d"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_main_Text = game::exe::var::text::main_Text;   // "main_Text"
constexpr u32 kText_slider0 = game::exe::var::text::slider0;   // "slider0"
constexpr u32 kText_slider_Group = game::exe::var::text::slider_Group;   // "slider_Group"
constexpr u32 kText_text_Group = game::exe::var::text::text_Group;   // "text_Group"
constexpr u32 kText_toggle_chkbox_Group = game::exe::var::text::toggle_chkbox_Group;   // "toggle_chkbox_Group"
constexpr u32 kText_toggle_text_Group = game::exe::var::text::toggle_text_Group;   // "toggle_text_Group"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<String>& g_E089F4 = global<Ref<String>>(game::exe::var::data::stateTexts);
inline Ref<String>* const table_E089F4 = &global<Ref<String>>(game::exe::var::data::stateTexts);
inline Ref<String>* const table_E089FC = &global<Ref<String>>(game::exe::var::data::data_E089FC);
inline Ref<String>* const table_E08A04 = &global<Ref<String>>(game::exe::var::data::data_E08A04);
inline Ref<String>* const table_E08A0C = &global<Ref<String>>(game::exe::var::data::data_E08A0C);
inline Ref<String>* const table_E08A20 = &global<Ref<String>>(game::exe::var::data::data_E08A20);
inline Ref<String>* const table_E08A38 = &global<Ref<String>>(game::exe::var::data::data_E08A38);
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(game::exe::var::helpBar);
inline s32* const table_E19630 = &global<s32>(game::exe::var::data::data_E19630);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<Object_19>& g_E198B8 = global<Ref<Object_19>>(game::exe::var::menus::options);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline Ref<Object_15>& g_F8895C = global<Ref<Object_15>>(game::exe::var::mission::screenSizes);
inline s32& g_F8D394 = global<s32>(game::exe::var::mission::renderer);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_SelectIndexSilently(Word self, Word a1) { return callVia<s32>(k3_00A9C8F0, game::exe::fn::hud::BSP_GuiListbox_SelectIndexSilently, self, {a1}); }
inline s32 GuiListbox_Clear(Word self) { return callVia<s32>(k3_00A9CDC0, game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline s32 GuiListbox_ClearOtherTwo(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A9CDF0, game::exe::fn::hud::BSP_GuiListbox_ClearOtherTwo, self, edx_, {a1}); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CEB0, game::exe::fn::hud::BSP_GuiListbox_SetField124, self, {a1, a2}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
template <class... A> s32 FormatString128(A... a) { return callVia<s32>(k3_004F9A80, game::exe::fn::other::BSP_FormatString128, 0, {Word(a)...}); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::frontEndFrame::setTitle, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ControlLayout_GetButtonFlags(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00527CB0, game::exe::fn::other::BSP_ControlLayout_GetButtonFlags, self, {a1, a2, a3, a4}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return callVia<s32>(k3_00549620, game::exe::fn::hud::BSP_MainMenuCommandOwner_SetHelpVariant, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 OptionsScreen_RowLabelAt(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_RowLabelAt, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 OptionsScreen_FindAutoControlGroup(Word self, Word edx_) { return callRegistersVia<s32>(k3_005F0390, game::exe::fn::other::BSP_OptionsScreen_FindAutoControlGroup, self, edx_); }
inline s32 OptionsScreen_SetRowValueText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005F0800, game::exe::fn::hud::BSP_OptionsScreen_SetRowValueText, self, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_RefreshHelpLine() { return callVia<s32>(k3_005F0CD0, game::exe::fn::optionsScreen::refreshHelpLine, 0); }
inline s32 OptionsScreen_ShowValueArrows(Word a1) { return callVia<s32>(k3_005F1620, game::exe::fn::other::BSP_OptionsScreen_ShowValueArrows, 0, {a1}); }
inline s32 OptionsScreen_BuildSettingsPage(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_005F24D0, game::exe::fn::other::BSP_OptionsScreen_BuildSettingsPage, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 OptionsScreen_RefreshVideoRows(Word self) { return callVia<s32>(k3_005F2F20, game::exe::fn::other::BSP_OptionsScreen_RefreshVideoRows, self); }
inline s32 OptionsScreen_RefreshControlRows(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_RefreshControlRows, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_Destroy(Word self, Word a1) { return callVia<s32>(k3_005F3B30, game::exe::fn::other::BSP_OptionsScreen_Destroy, self, {a1}); }
inline s32 GameSettings_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_GameSettings_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
