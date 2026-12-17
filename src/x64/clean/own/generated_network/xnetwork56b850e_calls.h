// xnetwork56b850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork56b850e_types.h"

namespace game::xnetwork56b850e {
constexpr u32 kText_ERROR = game::exe::var::text::ERROR_Text;   // "ERROR!"
constexpr u32 kText_FE_change_filter = game::exe::var::text::FE_change_filter;   // "FE.change_filter"
constexpr u32 kText_cucc_Group = game::exe::var::text::cucc_Group;   // "cucc_Group"
constexpr u32 kText_globals_accept = game::exe::var::text::globals_accept;   // "globals.accept"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_cancel = game::exe::var::text::globals_cancel;   // "globals.cancel"
constexpr u32 kText_globals_change = game::exe::var::text::globals_change;   // "globals.change"
constexpr u32 kText_globals_join = game::exe::var::text::globals_join;   // "globals.join"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_no = game::exe::var::text::globals_no;   // "globals.no"
constexpr u32 kText_globals_refresh = game::exe::var::text::globals_refresh;   // "globals.refresh"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_globals_showgamercard = game::exe::var::text::globals_showgamercard;   // "globals.showgamercard"
constexpr u32 kText_globals_yes = game::exe::var::text::globals_yes;   // "globals.yes"
constexpr u32 kText_nike_Icon = game::exe::var::text::nike_Icon;   // "nike_Icon"
constexpr u32 kText_scroll_left_Icon = game::exe::var::text::scroll_left_Icon;   // "scroll_left_Icon"
constexpr u32 kText_scroll_right_Icon = game::exe::var::text::scroll_right_Icon;   // "scroll_right_Icon"
constexpr u32 kText_setting_2_Text = game::exe::var::text::setting_2_Text;   // "setting_2_Text"
constexpr u32 kText_setting_name_Text = game::exe::var::text::setting_name_Text;   // "setting_name_Text"
constexpr u32 kText_setting_value_Text = game::exe::var::text::setting_value_Text;   // "setting_value_Text"
constexpr u32 kText_setting_var_Text = game::exe::var::text::setting_var_Text;   // "setting_var_Text"
inline s32& g_E086C0 = global<s32>(game::exe::var::data::data_E086C0);
inline s32* const table_E086C4 = &global<s32>(game::exe::var::data::data_E086C4);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline Ref<Object_19>& g_E19698 = global<Ref<Object_19>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(game::exe::var::networkSession);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_ClearItems(Word self) { return callVia<s32>(k3_00A9BF90, game::exe::fn::hud::BSP_GuiListbox_ClearItems, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_SetField124(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CEB0, game::exe::fn::hud::BSP_GuiListbox_SetField124, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline Object_18* GuiWidget_GetSize(Word self) { return callVia<Object_18*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline GuiWidget* STL_inst_425E50(Word self) { return callVia<GuiWidget*>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 MultiSessionBrowserScreen_GetSelectedSessionIndex(Word self) { return callVia<s32>(k3_005661C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_GetSelectedSession, self); }
inline u32 function_566310(Word self) { return callVia<u32>(k3_00566310, game::exe::fn::other::fn_566310, self); }
inline s32 MultiSessionBrowserScreen_FillSessionSettings(Word self) { return callVia<s32>(k3_0056D660, game::exe::fn::network::BSP_MultiSessionBrowserScreen_FillSessionSetting, self); }
inline s32 MultiSessionBrowserScreen_SetFilterValueText(Word self, Word a1, Word a2) { return callVia<s32>(k3_0056ED20, game::exe::fn::hud::BSP_MultiSessionBrowserScreen_SetFilterValueText, self, {a1, a2}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
