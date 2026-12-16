#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6191a0_types.h"

namespace game::h6191a0 {
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
constexpr u32 kText_icon_L_Icon = 0xCF4DDC;   // "icon_L_Icon"
constexpr u32 kText_number_Text = 0xCF4DD0;   // "number_Text"
constexpr u32 kText_circle_small_01_Group = 0xCF4DA8;   // "circle_small_01_Group"
constexpr u32 kText_circle_small_02_Group = 0xCF4D90;   // "circle_small_02_Group"
constexpr u32 kText_circle_HL_Icon = 0xCF4DC0;   // "circle_HL_Icon"
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, 0xAB64C0, self, {a1, a2}); }
inline Ref<Powerup>* STL_Map_Subscript(Word self, Word a1) { return call<Ref<Powerup>*>(0x6170F0, self, {a1}); }
inline u16* STL_StringMapCI_Subscript(Word self, Word a1) { return call<u16*>(0x617870, self, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, 0x65E870, 0, {a1, a2}); }
}
}
