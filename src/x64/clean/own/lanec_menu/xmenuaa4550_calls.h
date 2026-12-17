// xmenuaa4550_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaa4550_types.h"

namespace game::xmenuaa4550 {
constexpr u32 kTable_GuiNineSliceTemplate = game::exe::var::rdata::rdata_D5C980;   // table of functions
constexpr u32 kTable_GuiNineSliceTemplate_ = game::exe::var::rdata::rdata_D5C9C8;   // table of functions
constexpr u32 kText_BL_Icon = game::exe::var::text::BL_Icon;   // "BL_Icon"
constexpr u32 kText_BR_Icon = game::exe::var::text::BR_Icon;   // "BR_Icon"
constexpr u32 kText_B_Icon = game::exe::var::text::B_Icon;   // "B_Icon"
constexpr u32 kText_L_Icon = game::exe::var::text::L_Icon;   // "L_Icon"
constexpr u32 kText_R_Icon = game::exe::var::text::R_Icon;   // "R_Icon"
constexpr u32 kText_UL_Icon = game::exe::var::text::UL_Icon;   // "UL_Icon"
constexpr u32 kText_UR_Icon = game::exe::var::text::UR_Icon;   // "UR_Icon"
constexpr u32 kText_U_Icon = game::exe::var::text::U_Icon;   // "U_Icon"
inline float& g_E12FF0 = global<float>(game::exe::var::data::data_E12FF0);
inline s32& g_F8BE28 = global<s32>(game::exe::var::menu::nameTextAtStartValue);
namespace exe {
inline s32* GuiList_AllocateSentinel() { return callVia<s32*>(k3_00A9B720, game::exe::fn::hud::BSP_GuiList_AllocateSentinel, 0); }
inline s32 STL_List_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A9D560, game::exe::fn::other::STL_List_InsertRange_00a9d560, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 STL_rotate_ptr(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA1E60, game::exe::fn::other::STL_rotate_ptr_00aa1e60, self, edx_, {a1, a2, a3}); }
inline s32 STL_insertion_sort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AA2C80, game::exe::fn::other::STL_insertion_sort_00aa2c80, self, edx_, {a1}); }
inline s32 STL_AdjustHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA2E30, game::exe::fn::hud::STL_AdjustHeap_WidgetByName_00aa2e30, self, edx_, {a1, a2, a3}); }
inline s32 STL_UnguardedPartition_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AA34A0, game::exe::fn::hud::STL_UnguardedPartition_WidgetByName_00aa34a0, self, edx_, {a1, a2}); }
inline s32 STL_MakeHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA37D0, game::exe::fn::hud::STL_MakeHeap_WidgetByName_00aa37d0, self, edx_, {a1, a2, a3}); }
inline s32 STL_SortHeap_WidgetByName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AA4550, game::exe::fn::hud::STL_SortHeap_WidgetByName_00aa4550, self, edx_, {a1}); }
inline s32 STL_sort_loop(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AA4E00, game::exe::fn::other::STL_sort_loop_00aa4e00, self, edx_, {a1, a2}); }
inline s32 GuiWidget_GetSize(Word self) { return callVia<s32>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Object_63* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_63*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return callVia<Vec3*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_DeactivateAndRefreshBounds(Word self) { return callVia<s32>(k3_00AA7170, game::exe::fn::hud::BSP_GuiWidget_DeactivateAndRefreshBounds, self); }
inline bool GuiWidget_NameLess(Word a1, Word a2) { return callVia<bool>(k3_00AA7810, game::exe::fn::hud::BSP_GuiWidget_NameLess_00aa7810, 0, {a1, a2}); }
inline s32 STL_Med3_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AA7BF0, game::exe::fn::hud::STL_Med3_WidgetByName_00aa7bf0, self, edx_, {a1, a2}); }
inline s32 STL_PushHeap_WidgetByName(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA7C50, game::exe::fn::hud::STL_PushHeap_WidgetByName_00aa7c50, self, edx_, {a1, a2, a3}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 STL_insertion_sort_AA7F70(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::STL_insertion_sort_00aa7f70, self, edx_, {a1}); }
inline s32 STL_Median_WidgetByName(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AA8080, game::exe::fn::hud::STL_Median_WidgetByName_00aa8080, self, edx_, {a1, a2}); }
inline s32 STL_AdjustHeap_WidgetByName_AA8120(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA8120, game::exe::fn::hud::STL_AdjustHeap_WidgetByName_00aa8120, self, edx_, {a1, a2, a3}); }
inline s32 STL_UnguardedPartition_WidgetByName_AA8FB0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::hud::STL_UnguardedPartition_WidgetByName_00aa8fb0, self, edx_, {a1, a2}); }
inline s32 STL_MakeHeap_WidgetByName_AA92E0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AA92E0, game::exe::fn::hud::STL_MakeHeap_WidgetByName_00aa92e0, self, edx_, {a1, a2, a3}); }
inline s32 STL_SortHeap_WidgetByName_AAA260(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AAA260, game::exe::fn::hud::STL_SortHeap_WidgetByName_00aaa260, self, edx_, {a1}); }
inline s32 STL_sort_loop_AAA480(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AAA480, game::exe::fn::other::STL_sort_loop_00aaa480, self, edx_, {a1, a2}); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<s32>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiFrameBox_GetBorderIconLayout(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AB6CB0, game::exe::fn::hud::BSP_GuiFrameBox_GetBorderIconLayout, self, {a1, a2, a3, a4}); }
inline s32 GuiFrameBox_PlaceBorderIcon(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AC0610, game::exe::fn::hud::BSP_GuiFrameBox_PlaceBorderIcon, self, {a1, a2}); }
inline s32 GuiWidget_MeasurePaddedRelativeBounds(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00AC06C0, game::exe::fn::hud::BSP_GuiWidget_MeasurePaddedRelativeBounds, self, edx_, {a1, a2, a3}); }
inline s32 GuiFrameBox_SetIconExtent(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AC0970, game::exe::fn::hud::BSP_GuiFrameBox_SetIconExtent, 0, {a1, a2, a3}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Geometry_GetVertexStreamCount(Word self) { return callVia<s32>(k3_00B72B20, game::exe::fn::scene::streamCount, self); }
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return callVia<DrawSection*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_67* LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return callVia<Object_67*>(k3_004768D0, game::exe::fn::render::readPosition, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00492210, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, self, {a1, a2}); }
inline u32 function_519D50(Word self) { return callVia<u32>(k3_00519D50, game::exe::fn::menu::fn_519D50, self); }
inline s32 function_51A520(Word self) { return callVia<s32>(k3_0051A520, game::exe::fn::other::fn_51A520, self); }
inline s32 function_51BA70() { return callVia<s32>(k3_0051BA70, game::exe::fn::menu::fn_51BA70, 0); }
inline s32 function_52EB90(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0052EB90, game::exe::fn::other::fn_52EB90, self, {a1, a2, a3, a4}); }
}
}
