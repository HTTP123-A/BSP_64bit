// xmenuaa4550_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaa4550_types.h"

namespace game::xmenuaa4550 {
constexpr u32 kTable_GuiNineSliceTemplate = 0xD5C980;   // table of functions
constexpr u32 kTable_GuiNineSliceTemplate_ = 0xD5C9C8;   // table of functions
constexpr u32 kText_BL_Icon = 0xD5C998;   // "BL_Icon"
constexpr u32 kText_BR_Icon = 0xD5C988;   // "BR_Icon"
constexpr u32 kText_B_Icon = 0xD5C990;   // "B_Icon"
constexpr u32 kText_L_Icon = 0xD5C9A8;   // "L_Icon"
constexpr u32 kText_R_Icon = 0xD5C9A0;   // "R_Icon"
constexpr u32 kText_UL_Icon = 0xD5C9C0;   // "UL_Icon"
constexpr u32 kText_UR_Icon = 0xD5C9B0;   // "UR_Icon"
constexpr u32 kText_U_Icon = 0xD5C9B8;   // "U_Icon"
inline float& g_E12FF0 = global<float>(0xE12FF0);
inline s32& g_F8BE28 = global<s32>(0xF8BE28);
namespace exe {
inline s32* GuiList_AllocateSentinel() { return call<s32*>(0xA9B720, 0); }
inline s32 STL_List_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0xA9D560, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 STL_rotate_ptr(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA1E60, self, edx_, {a1, a2, a3}); }
inline s32 STL_insertion_sort(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xAA2C80, self, edx_, {a1}); }
inline s32 STL_AdjustHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA2E30, self, edx_, {a1, a2, a3}); }
inline s32 STL_UnguardedPartition_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA34A0, self, edx_, {a1, a2}); }
inline s32 STL_MakeHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA37D0, self, edx_, {a1, a2, a3}); }
inline s32 STL_SortHeap_WidgetByName(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xAA4550, self, edx_, {a1}); }
inline s32 STL_sort_loop(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA4E00, self, edx_, {a1, a2}); }
inline s32 GuiWidget_GetSize(Word self) { return call<s32>(0xAA6740, self); }
inline Object_63* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_63*>(0xAA6750, self, {a1}); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return call<Vec3*>(0xAA67F0, self); }
inline s32 GuiWidget_DeactivateAndRefreshBounds(Word self) { return call<s32>(0xAA7170, self); }
inline bool GuiWidget_NameLess(Word a1, Word a2) { return call<bool>(0xAA7810, 0, {a1, a2}); }
inline s32 STL_Med3_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA7BF0, self, edx_, {a1, a2}); }
inline s32 STL_PushHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA7C50, self, edx_, {a1, a2, a3}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 STL_insertion_sort_AA7F70(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xAA7F70, self, edx_, {a1}); }
inline s32 STL_Median_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA8080, self, edx_, {a1, a2}); }
inline s32 STL_AdjustHeap_WidgetByName_AA8120(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA8120, self, edx_, {a1, a2, a3}); }
inline s32 STL_UnguardedPartition_WidgetByName_AA8FB0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAA8FB0, self, edx_, {a1, a2}); }
inline s32 STL_MakeHeap_WidgetByName_AA92E0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xAA92E0, self, edx_, {a1, a2, a3}); }
inline s32 STL_SortHeap_WidgetByName_AAA260(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xAAA260, self, edx_, {a1}); }
inline s32 STL_sort_loop_AAA480(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAAA480, self, edx_, {a1, a2}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return call<s32>(0xAAB4C0, self, {a1}); }
inline s32 GuiFrameBox_GetBorderIconLayout(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAB6CB0, self, {a1, a2, a3, a4}); }
inline s32 GuiFrameBox_PlaceBorderIcon(Word self, Word a1, Word a2) { return call<s32>(0xAC0610, self, {a1, a2}); }
inline s32 GuiWidget_MeasurePaddedRelativeBounds(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AC06C0, 0xAC06C0, self, edx_, {a1, a2, a3}); }
inline s32 GuiFrameBox_SetIconExtent(Word a1, Word a2, Word a3) { return call<s32>(0xAC0970, 0, {a1, a2, a3}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Geometry_GetVertexStreamCount(Word self) { return call<s32>(0xB72B20, self); }
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return call<s32>(0xB73260, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(0xB732C0, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_67* LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return call<Object_67*>(0x4768D0, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x492210, self, {a1, a2}); }
inline u32 function_519D50(Word self) { return call<u32>(0x519D50, self); }
inline s32 function_51A520(Word self) { return call<s32>(0x51A520, self); }
inline s32 function_51BA70() { return callVia<s32>(k3_0051BA70, 0x51BA70, 0); }
inline s32 function_52EB90(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x52EB90, self, {a1, a2, a3, a4}); }
}
}
