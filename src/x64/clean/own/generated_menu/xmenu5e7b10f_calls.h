// xmenu5e7b10f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5e7b10f_types.h"

namespace game::xmenu5e7b10f {
constexpr u32 kText_FE_multimenu = 0xCF28CC;   // "FE_multimenu"
constexpr u32 kText_FE_multimenu_listbox = 0xCF28EC;   // "FE_multimenu_listbox"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_Ranked_Listbox = 0xCF28DC;   // "Ranked_Listbox"
constexpr u32 kText_achievement_0_Icon = 0xCF2760;   // "achievement_0_Icon"
constexpr u32 kText_achievement_Clipbox = 0xCF28A0;   // "achievement_Clipbox"
constexpr u32 kText_achievement_FrameBox = 0xCF28B4;   // "achievement_FrameBox"
constexpr u32 kText_achievement_Group = 0xCF288C;   // "achievement_Group"
constexpr u32 kText_achievement_description_Text = 0xCF283C;   // "achievement_description_Text"
constexpr u32 kText_achievement_name_Text = 0xCF2824;   // "achievement_name_Text"
constexpr u32 kText_arrow_bottom_Icon = 0xCF2878;   // "arrow_bottom_Icon"
constexpr u32 kText_arrow_top_Icon = 0xCEF8C4;   // "arrow_top_Icon"
constexpr u32 kText_multiscore_Text = 0xCF2804;   // "multiscore_Text"
constexpr u32 kText_multiscore_var_Text = 0xCF27F0;   // "multiscore_var_Text"
constexpr u32 kText_player_Group = 0xCF2814;   // "player_Group"
constexpr u32 kText_playername_Text = 0xCF27E0;   // "playername_Text"
constexpr u32 kText_playername_var_Text = 0xCF27CC;   // "playername_var_Text"
constexpr u32 kText_rank_Icon = 0xCEEE30;   // "rank_Icon"
constexpr u32 kText_rank_Text = 0xCEE964;   // "rank_Text"
constexpr u32 kText_rank_prog_Icon = 0xCF27AC;   // "rank_prog_Icon"
constexpr u32 kText_rank_prog_new_Icon = 0xCF2798;   // "rank_prog_new_Icon"
constexpr u32 kText_rank_var_Text = 0xCF27BC;   // "rank_var_Text"
constexpr u32 kText_rankgraf_FrameBox = 0xCF2784;   // "rankgraf_FrameBox"
constexpr u32 kText_select_FrameBox = 0xCF2774;   // "select_FrameBox"
constexpr u32 kText_slider_FrameBox = 0xCEE5BC;   // "slider_FrameBox"
constexpr u32 kText_slider_bg_Icon = 0xCF2868;   // "slider_bg_Icon"
constexpr u32 kText_text_Group = 0xCF285C;   // "text_Group"
inline s32& g_E19900 = global<s32>(0xE19900);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_9* GuiWidget_GetSize(Word self) { return call<Object_9*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return call<Vec3*>(0xAA67F0, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return call<s32>(0xAA7910, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GUI* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GUI*>(0xAAB4C0, self, {a1}); }
inline s32 GUI_SetStateTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB44B0, 0xAB44B0, self, {a1, a2, a3}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4FBE20(Word self) { return call<s32>(0x4FBE20, self); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return call<s32>(0x501FA0, self); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, 0x50A210, self, {a1}); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, 0x683380, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline s32 function_6B8B10(Word self) { return callVia<s32>(k3_006B8B10, 0x6B8B10, self); }
inline s32 STL_List_Begin(Word self, Word a1) { return call<s32>(0x6B8CC0, self, {a1}); }
}
}
