#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6179d0_types.h"

namespace game::h6179d0 {
constexpr u32 kText_Section = game::exe::var::text::Section;   // "_Section"
constexpr u32 kText_circle_HL_Icon = game::exe::var::text::circle_HL_Icon;   // "circle_HL_Icon"
constexpr u32 kText_circle_full = game::exe::var::text::circle_full;   // "circle_full_"
constexpr u32 kText_circle_full_0_Section = game::exe::var::text::circle_full_0_Section;   // "circle_full_0_Section"
constexpr u32 kText_circle_full_3_Section = game::exe::var::text::circle_full_3_Section;   // "circle_full_3_Section"
constexpr u32 kText_circle_small_01_Group = game::exe::var::text::circle_small_01_Group;   // "circle_small_01_Group"
constexpr u32 kText_circle_small_02_Group = game::exe::var::text::circle_small_02_Group;   // "circle_small_02_Group"
constexpr u32 kText_icon_L_Icon = game::exe::var::text::icon_L_Icon;   // "icon_L_Icon"
constexpr u32 kText_number_Text = game::exe::var::text::number_Text;   // "number_Text"
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(game::exe::var::view);
namespace exe {
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, game::exe::fn::hud::BSP_GuiIcon_AddState, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32* STL_Map_Subscript(Word self, Word a1) { return callVia<s32*>(k3_006170F0, game::exe::fn::script::STL_Map_Subscript_006170F0, self, {a1}); }
inline u16* STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<u16*>(k3_00617870, game::exe::fn::script::STL_StringMapCI_Subscript, self, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, game::exe::fn::hud::BSP_HudRadialIcon_SetLargeIconAlpha, 0, {a1, a2}); }
}
}
