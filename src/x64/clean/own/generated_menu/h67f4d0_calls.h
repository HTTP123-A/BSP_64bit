#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h67f4d0_types.h"

namespace game::h67f4d0 {
constexpr u32 kText_AlapIze_Group = game::exe::var::text::AlapIze_Group;   // "AlapIze_Group"
constexpr u32 kText_DescriptionBB_Text = game::exe::var::text::DescriptionBB_Text;   // "DescriptionBB_Text"
constexpr u32 kText_DescriptionB_Text = game::exe::var::text::DescriptionB_Text;   // "DescriptionB_Text"
constexpr u32 kText_DescriptionUL_Text = game::exe::var::text::DescriptionUL_Text;   // "DescriptionUL_Text"
constexpr u32 kText_DescriptionUR_Text = game::exe::var::text::DescriptionUR_Text;   // "DescriptionUR_Text"
constexpr u32 kText_Description_Group = game::exe::var::text::Description_Group;   // "Description_Group"
constexpr u32 kText_Description_Listbox = game::exe::var::text::Description_Listbox;   // "Description_Listbox"
constexpr u32 kText_Details_Group = game::exe::var::text::Details_Group;   // "Details_Group"
constexpr u32 kText_FlagJapLeft_AnimIcon = game::exe::var::text::FlagJapLeft_AnimIcon;   // "FlagJapLeft_AnimIcon"
constexpr u32 kText_FlagJapRight_AnimIcon = game::exe::var::text::FlagJapRight_AnimIcon;   // "FlagJapRight_AnimIcon"
constexpr u32 kText_FlagUSLeft_AnimIcon = game::exe::var::text::FlagUSLeft_AnimIcon;   // "FlagUSLeft_AnimIcon"
constexpr u32 kText_FlagUSRight_AnimIcon = game::exe::var::text::FlagUSRight_AnimIcon;   // "FlagUSRight_AnimIcon"
constexpr u32 kText_GroupName_Text = game::exe::var::text::GroupName_Text;   // "GroupName_Text"
constexpr u32 kText_GroupNyilNext_Icon = game::exe::var::text::GroupNyilNext_Icon;   // "GroupNyilNext_Icon"
constexpr u32 kText_GroupNyilPrev_Icon = game::exe::var::text::GroupNyilPrev_Icon;   // "GroupNyilPrev_Icon"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_NyilNext_Icon = game::exe::var::text::NyilNext_Icon;   // "NyilNext_Icon"
constexpr u32 kText_NyilPrev_Icon = game::exe::var::text::NyilPrev_Icon;   // "NyilPrev_Icon"
constexpr u32 kText_PicNext_Icon = game::exe::var::text::PicNext_Icon;   // "PicNext_Icon"
constexpr u32 kText_PicPrev_Icon = game::exe::var::text::PicPrev_Icon;   // "PicPrev_Icon"
constexpr u32 kText_Pic_Icon = game::exe::var::text::Pic_Icon;   // "Pic_Icon"
constexpr u32 kText_RedTitle_Group = game::exe::var::text::RedTitle_Group;   // "RedTitle_Group"
constexpr u32 kText_Select_a_unit_with_left_and_right = game::exe::var::text::Select_a_unit_with_left_and_right;   // "Select a unit with left and right"
constexpr u32 kText_Title_Text = game::exe::var::text::Title_Text;   // "Title_Text"
constexpr u32 kText_UNITLIB = game::exe::var::text::UNITLIB;   // "UNITLIB"
constexpr u32 kText_UnitLockedNext_Text = game::exe::var::text::UnitLockedNext_Text;   // "UnitLockedNext_Text"
constexpr u32 kText_UnitLockedPrev_Text = game::exe::var::text::UnitLockedPrev_Text;   // "UnitLockedPrev_Text"
constexpr u32 kText_UnitLocked_Text = game::exe::var::text::UnitLocked_Text;   // "UnitLocked_Text"
constexpr u32 kText_UnitMovie_Movie = game::exe::var::text::UnitMovie_Movie;   // "UnitMovie_Movie"
constexpr u32 kText_UnitNameNext_Text = game::exe::var::text::UnitNameNext_Text;   // "UnitNameNext_Text"
constexpr u32 kText_UnitNamePrev_Text = game::exe::var::text::UnitNamePrev_Text;   // "UnitNamePrev_Text"
constexpr u32 kText_UnitName_Text = game::exe::var::text::UnitName_Text;   // "UnitName_Text"
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 SceneRecordHeader_Destruct(Word self) { return callVia<s32>(k3_004C6520, game::exe::fn::other::BSP_SceneRecordHeader_Destruct, self); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return callVia<s32>(k3_004CB420, game::exe::fn::other::BSP_SceneEnvironmentBlock_ConstructDefault, self); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 FUN(Word self, Word a1) { return callVia<s32>(k3_0078C9B0, game::exe::fn::other::fn_78C9B0, self, {a1}); }
inline s32 OceanEnvironment_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0078DAA0, game::exe::fn::ocean::BSP_OceanEnvironment_Construct, self, {a1, a2}); }
}
}
