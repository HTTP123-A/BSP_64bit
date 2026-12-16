#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5f3b50_types.h"

namespace game::h5f3b50 {
constexpr u32 kText_FE_opt_title_dlc = 0xCF3A00;   // "FE.opt_title_dlc"
constexpr u32 kText_arrow_left_Icon = 0xCEB278;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = 0xCEB264;   // "arrow_right_Icon"
constexpr u32 kText_main_Text = 0xCEE4CC;   // "main_Text"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(0xE1930C);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<Object_4>& g_F8A304 = global<Ref<Object_4>>(0xF8A304);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline s32 GuiListbox_SelectIndexSilently(Word self, Word a1) { return call<s32>(0xA9C8F0, self, {a1}); }
inline s32 GuiListbox_Clear(Word self) { return call<s32>(0xA9CDC0, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, 0xAA6BC0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(0x5189B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return call<s32>(0x549620, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 OptionsScreen_RefreshHelpLine() { return call<s32>(0x5F0CD0, 0); }
inline s32 OptionsScreen_RefreshContentRows(Word self) { return call<s32>(0x5F2D20, self); }
}
}
