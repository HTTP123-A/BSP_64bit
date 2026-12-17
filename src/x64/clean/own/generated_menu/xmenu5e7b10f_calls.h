// xmenu5e7b10f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5e7b10f_types.h"

namespace game::xmenu5e7b10f {
constexpr u32 kText_FE_multimenu = game::exe::var::text::FE_multimenu;   // "FE_multimenu"
constexpr u32 kText_FE_multimenu_listbox = game::exe::var::text::FE_multimenu_listbox;   // "FE_multimenu_listbox"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_Ranked_Listbox = game::exe::var::text::Ranked_Listbox;   // "Ranked_Listbox"
constexpr u32 kText_achievement_0_Icon = game::exe::var::text::achievement_0_Icon;   // "achievement_0_Icon"
constexpr u32 kText_achievement_Clipbox = game::exe::var::text::achievement_Clipbox;   // "achievement_Clipbox"
constexpr u32 kText_achievement_FrameBox = game::exe::var::text::achievement_FrameBox;   // "achievement_FrameBox"
constexpr u32 kText_achievement_Group = game::exe::var::text::achievement_Group;   // "achievement_Group"
constexpr u32 kText_achievement_description_Text = game::exe::var::text::achievement_description_Text;   // "achievement_description_Text"
constexpr u32 kText_achievement_name_Text = game::exe::var::text::achievement_name_Text;   // "achievement_name_Text"
constexpr u32 kText_arrow_bottom_Icon = game::exe::var::text::arrow_bottom_Icon;   // "arrow_bottom_Icon"
constexpr u32 kText_arrow_top_Icon = game::exe::var::text::arrow_top_Icon;   // "arrow_top_Icon"
constexpr u32 kText_multiscore_Text = game::exe::var::text::multiscore_Text;   // "multiscore_Text"
constexpr u32 kText_multiscore_var_Text = game::exe::var::text::multiscore_var_Text;   // "multiscore_var_Text"
constexpr u32 kText_player_Group = game::exe::var::text::player_Group;   // "player_Group"
constexpr u32 kText_playername_Text = game::exe::var::text::playername_Text;   // "playername_Text"
constexpr u32 kText_playername_var_Text = game::exe::var::text::playername_var_Text;   // "playername_var_Text"
constexpr u32 kText_rank_Icon = game::exe::var::text::rank_Icon;   // "rank_Icon"
constexpr u32 kText_rank_Text = game::exe::var::text::rank_Text;   // "rank_Text"
constexpr u32 kText_rank_prog_Icon = game::exe::var::text::rank_prog_Icon;   // "rank_prog_Icon"
constexpr u32 kText_rank_prog_new_Icon = game::exe::var::text::rank_prog_new_Icon;   // "rank_prog_new_Icon"
constexpr u32 kText_rank_var_Text = game::exe::var::text::rank_var_Text;   // "rank_var_Text"
constexpr u32 kText_rankgraf_FrameBox = game::exe::var::text::rankgraf_FrameBox;   // "rankgraf_FrameBox"
constexpr u32 kText_select_FrameBox = game::exe::var::text::select_FrameBox;   // "select_FrameBox"
constexpr u32 kText_slider_FrameBox = game::exe::var::text::slider_FrameBox;   // "slider_FrameBox"
constexpr u32 kText_slider_bg_Icon = game::exe::var::text::slider_bg_Icon;   // "slider_bg_Icon"
constexpr u32 kText_text_Group = game::exe::var::text::text_Group;   // "text_Group"
inline s32& g_E19900 = global<s32>(game::exe::var::mission::awards);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_9* GuiWidget_GetSize(Word self) { return callVia<Object_9*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return callVia<Vec3*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return callVia<s32>(k3_00AA7910, game::exe::fn::hud::BSP_GuiWidget_SetLocalZ, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GUI* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GUI*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GUI_SetStateTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB44B0, game::exe::fn::render::BSP_GUI_SetStateTexture, self, {a1, a2, a3}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4FBE20(Word self) { return callVia<s32>(k3_004FBE20, game::exe::fn::other::fn_4FBE20, self); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return callVia<s32>(k3_00501FA0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, self); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, game::exe::fn::other::BSP_AwardRecord_CopyConstruct, self, {a1}); }
inline s32 GuiScroller_AttachScrollBar(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00683380, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline s32 function_6B8B10(Word self) { return callVia<s32>(k3_006B8B10, game::exe::fn::menu::fn_6B8B10, self); }
inline s32 STL_List_Begin(Word self, Word a1) { return callVia<s32>(k3_006B8CC0, game::exe::fn::other::STL_List_Begin_006b8cc0, self, {a1}); }
}
}
