// xmenu602280f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu602280f_types.h"

namespace game::xmenu602280f {
constexpr u32 kText_GUI_pause_objectives = 0xCF402C;   // "GUI_pause_objectives"
constexpr u32 kText_GUI_pause_objectives_FrameBox = 0xCF400C;   // "GUI_pause_objectives_FrameBox"
constexpr u32 kText_GUI_pause_single = 0xCF40D4;   // "GUI_pause_single"
constexpr u32 kText_GUI_pause_tip = 0xCF40C4;   // "GUI_pause_tip"
constexpr u32 kText_HintTitle_Listbox = 0xCF4078;   // "HintTitle_Listbox"
constexpr u32 kText_Primary_Listbox = 0xCF3FE4;   // "Primary_Listbox"
constexpr u32 kText_ScrollDown_Icon = 0xCEEE88;   // "ScrollDown_Icon"
constexpr u32 kText_ScrollUp_Icon = 0xCEEE98;   // "ScrollUp_Icon"
constexpr u32 kText_Secondary_Listbox = 0xCF3FD0;   // "Secondary_Listbox"
constexpr u32 kText_back_Icon = 0xCEE5B0;   // "back_Icon"
constexpr u32 kText_child_Group = 0xCF408C;   // "child_Group"
constexpr u32 kText_hint_title_Text = 0xCF40A8;   // "hint_title_Text"
constexpr u32 kText_info_Clipbox = 0xCF4068;   // "info_Clipbox"
constexpr u32 kText_info_Group = 0xCEEAE4;   // "info_Group"
constexpr u32 kText_info_Text = 0xCED834;   // "info_Text"
constexpr u32 kText_info_text_group = 0xCF4058;   // "info_text_group"
constexpr u32 kText_objectives_listbox_Text = 0xCF3FF4;   // "objectives_listbox_Text"
constexpr u32 kText_parent_Group = 0xCF4098;   // "parent_Group"
constexpr u32 kText_primary_objectives_Text = 0xCF3FB8;   // "primary_objectives_Text"
constexpr u32 kText_secondary_objectives_Text = 0xCF3F9C;   // "secondary_objectives_Text"
constexpr u32 kText_silverline_FrameBox = 0xCF4044;   // "silverline_FrameBox"
constexpr u32 kText_slider_FrameBox = 0xCEE5BC;   // "slider_FrameBox"
constexpr u32 kText_slider_Group = 0xCEE5F0;   // "slider_Group"
constexpr u32 kText_title_Group = 0xCF40B8;   // "title_Group"
constexpr u32 kText_title_Text = 0xCEC3D8;   // "title_Text"
inline s32& g_E19660 = global<s32>(0xE19660);
namespace exe {
inline s32 GuiListbox_SetLayoutFlags(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA9AC90, self, {a1, a2, a3}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_7* GuiWidget_GetSize(Word self) { return call<Object_7*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline s32 AwardTracker_ClearNewHintHistory(Word self) { return callVia<s32>(k3_00690CA0, 0x690CA0, self); }
}
}
