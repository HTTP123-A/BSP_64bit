#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5f3b50_types.h"

namespace game::h5f3b50 {
constexpr u32 kText_FE_opt_title_dlc = game::exe::var::text::FE_opt_title_dlc;   // "FE.opt_title_dlc"
constexpr u32 kText_arrow_left_Icon = game::exe::var::text::arrow_left_Icon;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = game::exe::var::text::arrow_right_Icon;   // "arrow_right_Icon"
constexpr u32 kText_main_Text = game::exe::var::text::main_Text;   // "main_Text"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(game::exe::var::helpBar);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<Object_4>& g_F8A304 = global<Ref<Object_4>>(game::exe::var::data::onlineEntry);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndexSilently(Word self, Word a1) { return callVia<s32>(k3_00A9C8F0, game::exe::fn::hud::BSP_GuiListbox_SelectIndexSilently, self, {a1}); }
inline s32 GuiListbox_Clear(Word self) { return callVia<s32>(k3_00A9CDC0, game::exe::fn::hud::BSP_GuiListbox_Clear, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::frontEndFrame::setTitle, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return callVia<s32>(k3_00549620, game::exe::fn::hud::BSP_MainMenuCommandOwner_SetHelpVariant, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 OptionsScreen_RefreshHelpLine() { return callVia<s32>(k3_005F0CD0, game::exe::fn::optionsScreen::refreshHelpLine, 0); }
inline s32 OptionsScreen_RefreshContentRows(Word self) { return callVia<s32>(k3_005F2D20, game::exe::fn::other::BSP_OptionsScreen_RefreshContentRows, self); }
}
}
