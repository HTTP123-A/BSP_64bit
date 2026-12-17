// xmenuaa5b40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaa5b40e_types.h"

namespace game::xmenuaa5b40e {
constexpr u32 kTable_GuiListbox = game::exe::vtable::MenuList;   // table of functions
constexpr u32 kTable_GuiManager = game::exe::var::rdata::rdata_D5BFCC;   // table of functions
constexpr u32 kTable_GuiWidget = game::exe::var::rdata::guiWidgetCopyVtable;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_BlendFactor = game::exe::var::text::BlendFactor;   // "BlendFactor"
constexpr u32 kText_Color = game::exe::var::text::Color;   // "Color"
constexpr u32 kText_HighColor = game::exe::var::text::HighColor;   // "HighColor"
constexpr u32 kText_Left = game::exe::var::text::Left;   // "Left"
constexpr u32 kText_LowColor = game::exe::var::text::LowColor;   // "LowColor"
constexpr u32 kText_MouseBlock = game::exe::var::text::MouseBlock;   // "MouseBlock"
constexpr u32 kText_MouseHit = game::exe::var::text::MouseHit;   // "MouseHit"
constexpr u32 kText_MovieName = game::exe::var::text::MovieName;   // "MovieName"
constexpr u32 kText_Pivot = game::exe::var::text::Pivot;   // "Pivot"
constexpr u32 kText_Pos = game::exe::var::text::Pos;   // "Pos"
constexpr u32 kText_Right = game::exe::var::text::Right;   // "Right"
constexpr u32 kText_Rotate = game::exe::var::text::Rotate;   // "Rotate"
constexpr u32 kText_Scale = game::exe::var::text::Scale;   // "Scale"
constexpr u32 kText_Size = game::exe::var::text::Size;   // "Size"
constexpr u32 kText_Visible = game::exe::var::text::Visible;   // "Visible"
constexpr u32 kText_WideScreenAlign = game::exe::var::text::WideScreenAlign;   // "WideScreenAlign"
inline s32& g_F8BC5C = global<s32>(game::exe::var::data::data_F8BC5C);
inline float& g_F8BC74 = global<float>(game::exe::var::data::data_F8BC74);
inline float& g_F8BC78 = global<float>(game::exe::var::data::data_F8BC78);
inline float& g_F8BCCC = global<float>(game::exe::var::data::data_F8BCCC);
inline float& g_F8BCD0 = global<float>(game::exe::var::data::data_F8BCD0);
inline float& g_F8BCD4 = global<float>(game::exe::var::data::data_F8BCD4);
inline float& g_F8BCD8 = global<float>(game::exe::var::data::data_F8BCD8);
inline u8& g_F8BCDC = global<u8>(game::exe::var::data::data_F8BCDC);
inline float& g_F8BCE0 = global<float>(game::exe::var::data::data_F8BCE0);
inline float& g_F8BCE4 = global<float>(game::exe::var::data::data_F8BCE4);
inline float& g_F8BCE8 = global<float>(game::exe::var::data::data_F8BCE8);
inline float& g_F8BCEC = global<float>(game::exe::var::data::data_F8BCEC);
inline u8& g_F8BCF0 = global<u8>(game::exe::var::data::data_F8BCF0);
inline Ref<Object_30>& g_109CF04 = global<Ref<Object_30>>(game::exe::var::application);
namespace exe {
inline s32 GuiList_AllocateSentinel() { return callVia<s32>(k3_00A9B720, game::exe::fn::hud::BSP_GuiList_AllocateSentinel, 0); }
inline GeneratedModel* GuiWidget_ListAllocateNode(Word a1, Word a2, Word a3) { return callVia<GeneratedModel*>(k3_00A9B790, game::exe::fn::planes::BSP_GuiWidget_ListAllocateNode, 0, {a1, a2, a3}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return callVia<s32>(k3_00A9D480, game::exe::fn::other::STL_xlen_throw_00a9d480, self, {a1}); }
inline GuiLayout* GuiLayout_WidgetTypeForKey(Word self, Word eax_) { return callWith<GuiLayout*>(game::exe::fn::hud::BSP_GuiLayout_WidgetTypeForKey, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_GuiManagerList_AllocateSentinel() { return callVia<s32>(k3_00AA2820, game::exe::fn::hud::STL_GuiManagerList_AllocateSentinel, 0); }
inline Object_7* STL_GuiManagerTree_AllocateNode() { return callVia<Object_7*>(k3_00AA2920, game::exe::fn::hud::STL_GuiManagerTree_AllocateNode, 0); }
inline s32 STL_GuiTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AA49E0, game::exe::fn::hud::STL_GuiTree_EraseRange_00aa49e0, self, {a1, a2, a3, a4, a5}); }
inline s32 GuiStringList_Clear_Provisional(Word self) { return callVia<s32>(k3_00AA51D0, game::exe::fn::hud::BSP_GuiStringList_Clear_Provisional, self); }
inline s32 STL_WidgetList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AA57C0, game::exe::fn::hud::STL_WidgetList_CopyConstruct_00aa57c0, self, {a1}); }
inline s32 GuiWidget_CollectSortedChildren(Word self, Word edx_) { return callRegistersVia<s32>(k3_00AA5A00, game::exe::fn::hud::BSP_GuiWidget_CollectSortedChildren, self, edx_); }
inline GeneratedModel* GuiLayout_CreateWidgetOfType(Word self, Word edx_) { return callRegistersVia<GeneratedModel*>(k3_00AA6560, game::exe::fn::guiLayout::createWidgetOfType, self, edx_); }
inline Object_17* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_17*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_RecomposeLocalTransform(Word self) { return callVia<s32>(k3_00AA7220, game::exe::fn::widget::recompose, self); }
inline s32 GuiWidget_DetachChild(Word self, Word a1) { return callVia<s32>(k3_00AA83A0, game::exe::fn::hud::BSP_GuiWidget_DetachChild, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AA9520, game::exe::fn::menu::copyWidget, self, {a1}); }
inline s32 STL_sort_loop(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AAA480, game::exe::fn::other::STL_sort_loop_00aaa480, self, edx_, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline Object_27* Node_GetNameHeader(Word self) { return callVia<Object_27*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return callVia<GeneratedModel*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
}
}
