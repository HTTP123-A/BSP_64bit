// xmenuac85a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuac85a0e_types.h"

namespace game::xmenuac85a0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Alignment = 0xD5CDB0;   // "Alignment"
constexpr u32 kText_BackArrow_Icon = 0xD5CDF0;   // "_BackArrow_Icon"
constexpr u32 kText_Background_Icon = 0xD5CDCC;   // "_Background_Icon"
constexpr u32 kText_ForwArrow_Icon = 0xD5CDE0;   // "_ForwArrow_Icon"
constexpr u32 kText_Horizontal_Scrollbar = 0xD5CE34;   // "_Horizontal_Scrollbar"
constexpr u32 kText_MaxValue = 0xD5CD8C;   // "MaxValue"
constexpr u32 kText_MinValue = 0xD5CD98;   // "MinValue"
constexpr u32 kText_Slider_Icon = 0xD5CDBC;   // "_Slider_Icon"
constexpr u32 kText_Vertical = 0xD5CDA4;   // "Vertical"
constexpr u32 kText_Vertical_Scrollbar = 0xD5CE4C;   // "_Vertical_Scrollbar"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 STL_PointerVector_CopyConstruct(Word self, Word a1) { return call<s32>(0xAA4C50, self, {a1}); }
inline Object_9* GuiWidget_GetSize(Word self) { return call<Object_9*>(0xAA6740, self); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByNameSuffix(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAA2B0, 0xAAA2B0, self, {a1}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline s32 GuiScrollbar_SetValue(Word self, Word a1) { return call<s32>(0xAC7D00, self, {a1}); }
inline s32 GuiScrollbar_SetMinimum(Word self, Word a1) { return call<s32>(0xAC7D80, self, {a1}); }
inline s32 function_AC9E70(Word a1, Word a2, Word a3) { return call<s32>(0xAC9E70, 0, {a1, a2, a3}); }
inline s32 STL_DwordVectorRecordRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xACA730, self, edx_, {a1, a2}); }
inline Object_13* function_ACA7E0(Word self, Word a1) { return callVia<Object_13*>(k3_00ACA7E0, 0xACA7E0, self, {a1}); }
inline Object_14* function_ACA980(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_00ACA980, 0xACA980, 0, {a1, a2, a3}); }
inline Object_14* function_ACAF10(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_00ACAF10, 0xACAF10, 0, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline bool TMPL_DwordVector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_0051BC10, 0x51BC10, self, {a1}); }
inline s32 function_5A03C0(Word a1, Word a2, Word a3) { return call<s32>(0x5A03C0, 0, {a1, a2, a3}); }
inline s32 function_5A15D0(Word self) { return call<s32>(0x5A15D0, self); }
}
}
