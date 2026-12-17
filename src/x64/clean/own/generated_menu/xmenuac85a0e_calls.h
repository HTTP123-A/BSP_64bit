// xmenuac85a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuac85a0e_types.h"

namespace game::xmenuac85a0e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Alignment = game::exe::var::text::Alignment;   // "Alignment"
constexpr u32 kText_BackArrow_Icon = game::exe::var::text::BackArrow_Icon;   // "_BackArrow_Icon"
constexpr u32 kText_Background_Icon = game::exe::var::text::Background_Icon_D5CDCC;   // "_Background_Icon"
constexpr u32 kText_ForwArrow_Icon = game::exe::var::text::ForwArrow_Icon;   // "_ForwArrow_Icon"
constexpr u32 kText_Horizontal_Scrollbar = game::exe::var::text::Horizontal_Scrollbar;   // "_Horizontal_Scrollbar"
constexpr u32 kText_MaxValue = game::exe::var::text::MaxValue;   // "MaxValue"
constexpr u32 kText_MinValue = game::exe::var::text::MinValue;   // "MinValue"
constexpr u32 kText_Slider_Icon = game::exe::var::text::Slider_Icon;   // "_Slider_Icon"
constexpr u32 kText_Vertical = game::exe::var::text::Vertical;   // "Vertical"
constexpr u32 kText_Vertical_Scrollbar = game::exe::var::text::Vertical_Scrollbar;   // "_Vertical_Scrollbar"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 STL_PointerVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AA4C50, game::exe::fn::other::STL_PointerVector_CopyConstruct_00aa4c50, self, {a1}); }
inline Object_9* GuiWidget_GetSize(Word self) { return callVia<Object_9*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByNameSuffix(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAA2B0, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, self, {a1}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline s32 GuiScrollbar_SetValue(Word self, Word a1) { return callVia<s32>(k3_00AC7D00, game::exe::fn::guiScrollbar::setValue, self, {a1}); }
inline s32 GuiScrollbar_SetMinimum(Word self, Word a1) { return callVia<s32>(k3_00AC7D80, game::exe::fn::hud::BSP_GuiScrollbar_SetMinimum, self, {a1}); }
inline s32 function_AC9E70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AC9E70, game::exe::fn::other::fn_AC9E70, 0, {a1, a2, a3}); }
inline s32 STL_DwordVectorRecordRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00ACA730, game::exe::fn::stl::dwordVectorRecordRangeDestroy, self, edx_, {a1, a2}); }
inline Object_13* function_ACA7E0(Word self, Word a1) { return callVia<Object_13*>(k3_00ACA7E0, game::exe::fn::menu::fn_ACA7E0, self, {a1}); }
inline Object_14* function_ACA980(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_00ACA980, game::exe::fn::menu::fn_ACA980, 0, {a1, a2, a3}); }
inline Object_14* function_ACAF10(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_00ACAF10, game::exe::fn::menu::fn_ACAF10, 0, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline bool TMPL_DwordVector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_0051BC10, game::exe::fn::other::TMPL_DwordVector_ConstructN_0051bc10, self, {a1}); }
inline s32 function_5A03C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005A03C0, game::exe::fn::menu::fn_5A03C0, 0, {a1, a2, a3}); }
inline s32 function_5A15D0(Word self) { return callVia<s32>(k3_005A15D0, game::exe::fn::menu::fn_5A15D0, self); }
}
}
