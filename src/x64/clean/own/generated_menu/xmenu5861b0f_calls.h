// xmenu5861b0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5861b0f_types.h"

namespace game::xmenu5861b0f {
constexpr u32 kFunction_MainMenu_OnMovieAdvance = 0x5861A0;
constexpr u32 kText_FE_briefing = 0xCEFB34;   // "FE_briefing"
constexpr u32 kText_FE_briefing_grid = 0xCEC970;   // "FE_briefing_grid"
constexpr u32 kText_FE_main = 0xCE7A70;   // "FE_main"
constexpr u32 kText_FE_main_listbox = 0xCEFB6C;   // "FE_main_listbox"
constexpr u32 kText_FE_worldmap_historical = 0xCEFB54;   // "FE_worldmap_historical"
constexpr u32 kText_ListBox_Group = 0xCEF900;   // "ListBox_Group"
constexpr u32 kText_ListBox_Text = 0xCEF8A0;   // "ListBox_Text"
constexpr u32 kText_MainListbox_Text = 0xCEC040;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_New_Group = 0xCED184;   // "New_Group"
constexpr u32 kText_Primary_Text = 0xCEFB24;   // "Primary_Text"
constexpr u32 kText_SmallListBox_Group = 0xCEF8EC;   // "SmallListBox_Group"
constexpr u32 kText_Sub_Listbox = 0xCEF8E0;   // "Sub_Listbox"
constexpr u32 kText_TextBox_Group = 0xCECC54;   // "TextBox_Group"
constexpr u32 kText_TextBox_Text = 0xCECC64;   // "TextBox_Text"
constexpr u32 kText_arrow_botton_Icon = 0xCEF8B0;   // "arrow_botton_Icon"
constexpr u32 kText_arrow_botton_scroll_Icon = 0xCEB1B8;   // "arrow_botton_scroll_Icon"
constexpr u32 kText_arrow_top_Icon = 0xCEF8C4;   // "arrow_top_Icon"
constexpr u32 kText_arrow_top_scroll_Icon = 0xCEB1D4;   // "arrow_top_scroll_Icon"
constexpr u32 kText_background_Icon = 0xCED31C;   // "background_Icon"
constexpr u32 kText_bg_01_Icon = 0xCEF910;   // "bg_01_Icon"
constexpr u32 kText_bg_01_anim_Movie = 0xCEFB40;   // "bg_01_anim_Movie"
constexpr u32 kText_bigtextbg_FrameBox = 0xCEFABC;   // "bigtextbg_FrameBox"
constexpr u32 kText_checkpoint_FrameBox = 0xCEF990;   // "checkpoint_FrameBox"
constexpr u32 kText_checkpoint_Text = 0xCEF9A4;   // "checkpoint_Text"
constexpr u32 kText_content_main_Text = 0xCEB1EC;   // "content_main_Text"
constexpr u32 kText_dest_2_Text = 0xCEFAF4;   // "dest_2_Text"
constexpr u32 kText_dest_Text = 0xCEFB00;   // "dest_Text"
constexpr u32 kText_historical_Group = 0xCEFAD0;   // "historical_Group"
constexpr u32 kText_hl_bg_FrameBox = 0xCEFAE4;   // "hl_bg_FrameBox"
constexpr u32 kText_medal1_Icon = 0xCEF984;   // "medal1_Icon"
constexpr u32 kText_mission_date_Text = 0xCEF9B4;   // "mission_date_Text"
constexpr u32 kText_mission_mapflag_template_Icon = 0xCEFA10;   // "mission_mapflag_template_Icon"
constexpr u32 kText_mission_mappoint_template_Icon = 0xCEFA30;   // "mission_mappoint_template_Icon"
constexpr u32 kText_mission_name_Text = 0xCEF9E8;   // "mission_name_Text"
constexpr u32 kText_mission_name_backg_FrameBox = 0xCEF9CC;   // "mission_name_backg_FrameBox"
constexpr u32 kText_mission_pic_Group = 0xCEFA78;   // "mission_pic_Group"
constexpr u32 kText_missionpicture_Icon = 0xCEF9FC;   // "missionpicture_Icon"
constexpr u32 kText_missions_JP_DLC_Group = 0xCEF92C;   // "missions_JP_DLC_Group"
constexpr u32 kText_missions_JP_Group = 0xCEF95C;   // "missions_JP_Group"
constexpr u32 kText_missions_US_DLC_Group = 0xCEF944;   // "missions_US_DLC_Group"
constexpr u32 kText_missions_US_Group = 0xCEF970;   // "missions_US_Group"
constexpr u32 kText_num_2_Text = 0xCEFB0C;   // "num_2_Text"
constexpr u32 kText_num_Text = 0xCEFB18;   // "num_Text"
constexpr u32 kText_selector_Icon = 0xCEFA50;   // "selector_Icon"
constexpr u32 kText_slider_Group = 0xCEE5F0;   // "slider_Group"
constexpr u32 kText_test_Clipbox = 0xCEB210;   // "test_Clipbox"
constexpr u32 kText_textbackground_FrameBox = 0xCEFA60;   // "textbackground_FrameBox"
constexpr u32 kText_textbox_Group = 0xCEB200;   // "textbox_Group"
constexpr u32 kText_textx_scroll_FrameBox = 0xCEFAA4;   // "textx_scroll_FrameBox"
constexpr u32 kText_textx_scroll_bg_Icon = 0xCEFA8C;   // "textx_scroll_bg_Icon"
constexpr u32 kText_training_Group = 0xCEF91C;   // "training_Group"
constexpr u32 kText_video_Movie = 0xCEBE20;   // "video_Movie"
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_10* GuiWidget_GetSize(Word self) { return call<Object_10*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 MainMenuListLayout_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return call<s32>(0x541B80, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 MainMenuTextLayout_Initialize(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callWith<s32>(0x543710, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
