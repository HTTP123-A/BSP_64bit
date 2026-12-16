#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h67f4d0_types.h"

namespace game::h67f4d0 {
constexpr u32 kText_AlapIze_Group = 0xCF6F54;   // "AlapIze_Group"
constexpr u32 kText_DescriptionBB_Text = 0xCF6F04;   // "DescriptionBB_Text"
constexpr u32 kText_DescriptionB_Text = 0xCF6F18;   // "DescriptionB_Text"
constexpr u32 kText_DescriptionUL_Text = 0xCF6F40;   // "DescriptionUL_Text"
constexpr u32 kText_DescriptionUR_Text = 0xCF6F2C;   // "DescriptionUR_Text"
constexpr u32 kText_Description_Group = 0xCF6F80;   // "Description_Group"
constexpr u32 kText_Description_Listbox = 0xCF6EF0;   // "Description_Listbox"
constexpr u32 kText_Details_Group = 0xCF6FA4;   // "Details_Group"
constexpr u32 kText_FlagJapLeft_AnimIcon = 0xCF6EB4;   // "FlagJapLeft_AnimIcon"
constexpr u32 kText_FlagJapRight_AnimIcon = 0xCF6E84;   // "FlagJapRight_AnimIcon"
constexpr u32 kText_FlagUSLeft_AnimIcon = 0xCF6ECC;   // "FlagUSLeft_AnimIcon"
constexpr u32 kText_FlagUSRight_AnimIcon = 0xCF6E9C;   // "FlagUSRight_AnimIcon"
constexpr u32 kText_GroupName_Text = 0xCF6EE0;   // "GroupName_Text"
constexpr u32 kText_GroupNyilNext_Icon = 0xCF7024;   // "GroupNyilNext_Icon"
constexpr u32 kText_GroupNyilPrev_Icon = 0xCF7038;   // "GroupNyilPrev_Icon"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_NyilNext_Icon = 0xCF704C;   // "NyilNext_Icon"
constexpr u32 kText_NyilPrev_Icon = 0xCF705C;   // "NyilPrev_Icon"
constexpr u32 kText_PicNext_Icon = 0xCF706C;   // "PicNext_Icon"
constexpr u32 kText_PicPrev_Icon = 0xCF707C;   // "PicPrev_Icon"
constexpr u32 kText_Pic_Icon = 0xCF708C;   // "Pic_Icon"
constexpr u32 kText_RedTitle_Group = 0xCF6F64;   // "RedTitle_Group"
constexpr u32 kText_Select_a_unit_with_left_and_right = 0xCF7098;   // "Select a unit with left and right"
constexpr u32 kText_Title_Text = 0xCF6F74;   // "Title_Text"
constexpr u32 kText_UNITLIB = 0xCF70BC;   // "UNITLIB"
constexpr u32 kText_UnitLockedNext_Text = 0xCF6FB4;   // "UnitLockedNext_Text"
constexpr u32 kText_UnitLockedPrev_Text = 0xCF6FC8;   // "UnitLockedPrev_Text"
constexpr u32 kText_UnitLocked_Text = 0xCF6FDC;   // "UnitLocked_Text"
constexpr u32 kText_UnitMovie_Movie = 0xCF6F94;   // "UnitMovie_Movie"
constexpr u32 kText_UnitNameNext_Text = 0xCF6FEC;   // "UnitNameNext_Text"
constexpr u32 kText_UnitNamePrev_Text = 0xCF7000;   // "UnitNamePrev_Text"
constexpr u32 kText_UnitName_Text = 0xCF7014;   // "UnitName_Text"
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 SceneRecordHeader_Destruct(Word self) { return call<s32>(0x4C6520, self); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return call<s32>(0x4CB420, self); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 FUN(Word self, Word a1) { return callVia<s32>(k3_0078C9B0, 0x78C9B0, self, {a1}); }
inline s32 OceanEnvironment_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0078DAA0, 0x78DAA0, self, {a1, a2}); }
}
}
