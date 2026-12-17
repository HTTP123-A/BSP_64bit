#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6191a0_types.h"

namespace game::h6191a0 {
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
constexpr u32 kText_icon_L_Icon = game::exe::var::text::icon_L_Icon;   // "icon_L_Icon"
constexpr u32 kText_number_Text = game::exe::var::text::number_Text;   // "number_Text"
constexpr u32 kText_circle_small_01_Group = game::exe::var::text::circle_small_01_Group;   // "circle_small_01_Group"
constexpr u32 kText_circle_small_02_Group = game::exe::var::text::circle_small_02_Group;   // "circle_small_02_Group"
constexpr u32 kText_circle_HL_Icon = game::exe::var::text::circle_HL_Icon;   // "circle_HL_Icon"
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, game::exe::fn::hud::BSP_GuiIcon_AddState, self, {a1, a2}); }
inline Ref<Powerup>* STL_Map_Subscript(Word self, Word a1) { return callVia<Ref<Powerup>*>(k3_006170F0, game::exe::fn::script::STL_Map_Subscript_006170F0, self, {a1}); }
inline u16* STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<u16*>(k3_00617870, game::exe::fn::script::STL_StringMapCI_Subscript, self, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, game::exe::fn::hud::BSP_HudRadialIcon_SetLargeIconAlpha, 0, {a1, a2}); }
}
}
