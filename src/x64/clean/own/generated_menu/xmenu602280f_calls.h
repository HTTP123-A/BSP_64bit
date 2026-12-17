// xmenu602280f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu602280f_types.h"

namespace game::xmenu602280f {
constexpr u32 kText_GUI_pause_objectives = game::exe::var::text::GUI_pause_objectives;   // "GUI_pause_objectives"
constexpr u32 kText_GUI_pause_objectives_FrameBox = game::exe::var::text::GUI_pause_objectives_FrameBox;   // "GUI_pause_objectives_FrameBox"
constexpr u32 kText_GUI_pause_single = game::exe::var::text::GUI_pause_single;   // "GUI_pause_single"
constexpr u32 kText_GUI_pause_tip = game::exe::var::text::GUI_pause_tip;   // "GUI_pause_tip"
constexpr u32 kText_HintTitle_Listbox = game::exe::var::text::HintTitle_Listbox;   // "HintTitle_Listbox"
constexpr u32 kText_Primary_Listbox = game::exe::var::text::Primary_Listbox;   // "Primary_Listbox"
constexpr u32 kText_ScrollDown_Icon = game::exe::var::text::ScrollDown_Icon;   // "ScrollDown_Icon"
constexpr u32 kText_ScrollUp_Icon = game::exe::var::text::ScrollUp_Icon;   // "ScrollUp_Icon"
constexpr u32 kText_Secondary_Listbox = game::exe::var::text::Secondary_Listbox;   // "Secondary_Listbox"
constexpr u32 kText_back_Icon = game::exe::var::text::back_Icon;   // "back_Icon"
constexpr u32 kText_child_Group = game::exe::var::text::child_Group;   // "child_Group"
constexpr u32 kText_hint_title_Text = game::exe::var::text::hint_title_Text;   // "hint_title_Text"
constexpr u32 kText_info_Clipbox = game::exe::var::text::info_Clipbox;   // "info_Clipbox"
constexpr u32 kText_info_Group = game::exe::var::text::info_Group;   // "info_Group"
constexpr u32 kText_info_Text = game::exe::var::text::info_Text;   // "info_Text"
constexpr u32 kText_info_text_group = game::exe::var::text::info_text_group;   // "info_text_group"
constexpr u32 kText_objectives_listbox_Text = game::exe::var::text::objectives_listbox_Text;   // "objectives_listbox_Text"
constexpr u32 kText_parent_Group = game::exe::var::text::parent_Group;   // "parent_Group"
constexpr u32 kText_primary_objectives_Text = game::exe::var::text::primary_objectives_Text;   // "primary_objectives_Text"
constexpr u32 kText_secondary_objectives_Text = game::exe::var::text::secondary_objectives_Text;   // "secondary_objectives_Text"
constexpr u32 kText_silverline_FrameBox = game::exe::var::text::silverline_FrameBox;   // "silverline_FrameBox"
constexpr u32 kText_slider_FrameBox = game::exe::var::text::slider_FrameBox;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = game::exe::var::text::slider_Group;   // "slider_Group"
constexpr u32 kText_title_Group = game::exe::var::text::title_Group;   // "title_Group"
constexpr u32 kText_title_Text = game::exe::var::text::title_Text;   // "title_Text"
inline s32& g_E19660 = global<s32>(game::exe::var::data::data_E19660);
namespace exe {
inline s32 GuiListbox_SetLayoutFlags(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9AC90, game::exe::fn::hud::BSP_GuiListbox_SetLayoutFlags, self, {a1, a2, a3}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_7* GuiWidget_GetSize(Word self) { return callVia<Object_7*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline s32 AwardTracker_ClearNewHintHistory(Word self) { return callVia<s32>(k3_00690CA0, game::exe::fn::other::BSP_AwardTracker_ClearNewHintHistory, self); }
}
}
