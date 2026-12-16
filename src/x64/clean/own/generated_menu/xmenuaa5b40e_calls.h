// xmenuaa5b40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaa5b40e_types.h"

namespace game::xmenuaa5b40e {
constexpr u32 kTable_GuiListbox = 0xD5BBF8;   // table of functions
constexpr u32 kTable_GuiManager = 0xD5BFCC;   // table of functions
constexpr u32 kTable_GuiWidget = 0xD5C130;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_BlendFactor = 0xD5C1FC;   // "BlendFactor"
constexpr u32 kText_Color = 0xCE93F8;   // "Color"
constexpr u32 kText_HighColor = 0xD5C208;   // "HighColor"
constexpr u32 kText_Left = 0xCE92E4;   // "Left"
constexpr u32 kText_LowColor = 0xD5C214;   // "LowColor"
constexpr u32 kText_MouseBlock = 0xD5C1D8;   // "MouseBlock"
constexpr u32 kText_MouseHit = 0xD5C1CC;   // "MouseHit"
constexpr u32 kText_MovieName = 0xCF1698;   // "MovieName"
constexpr u32 kText_Pivot = 0xD5C228;   // "Pivot"
constexpr u32 kText_Pos = 0xCF168C;   // "Pos"
constexpr u32 kText_Right = 0xCE92DC;   // "Right"
constexpr u32 kText_Rotate = 0xD5C220;   // "Rotate"
constexpr u32 kText_Scale = 0xCE60AC;   // "Scale"
constexpr u32 kText_Size = 0xCFF278;   // "Size"
constexpr u32 kText_Visible = 0xD5C1E4;   // "Visible"
constexpr u32 kText_WideScreenAlign = 0xD5C1EC;   // "WideScreenAlign"
inline s32& g_F8BC5C = global<s32>(0xF8BC5C);
inline float& g_F8BC74 = global<float>(0xF8BC74);
inline float& g_F8BC78 = global<float>(0xF8BC78);
inline float& g_F8BCCC = global<float>(0xF8BCCC);
inline float& g_F8BCD0 = global<float>(0xF8BCD0);
inline float& g_F8BCD4 = global<float>(0xF8BCD4);
inline float& g_F8BCD8 = global<float>(0xF8BCD8);
inline u8& g_F8BCDC = global<u8>(0xF8BCDC);
inline float& g_F8BCE0 = global<float>(0xF8BCE0);
inline float& g_F8BCE4 = global<float>(0xF8BCE4);
inline float& g_F8BCE8 = global<float>(0xF8BCE8);
inline float& g_F8BCEC = global<float>(0xF8BCEC);
inline u8& g_F8BCF0 = global<u8>(0xF8BCF0);
inline Ref<Object_30>& g_109CF04 = global<Ref<Object_30>>(0x109CF04);
namespace exe {
inline s32 GuiList_AllocateSentinel() { return call<s32>(0xA9B720, 0); }
inline GeneratedModel* GuiWidget_ListAllocateNode(Word a1, Word a2, Word a3) { return call<GeneratedModel*>(0xA9B790, 0, {a1, a2, a3}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return call<s32>(0xA9D480, self, {a1}); }
inline GuiLayout* GuiLayout_WidgetTypeForKey(Word self, Word eax_) { return callWith<GuiLayout*>(0xAA2490, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_GuiManagerList_AllocateSentinel() { return call<s32>(0xAA2820, 0); }
inline Object_7* STL_GuiManagerTree_AllocateNode() { return call<Object_7*>(0xAA2920, 0); }
inline s32 STL_GuiTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xAA49E0, self, {a1, a2, a3, a4, a5}); }
inline s32 GuiStringList_Clear_Provisional(Word self) { return call<s32>(0xAA51D0, self); }
inline s32 STL_WidgetList_CopyConstruct(Word self, Word a1) { return call<s32>(0xAA57C0, self, {a1}); }
inline s32 GuiWidget_CollectSortedChildren(Word self, Word edx_) { return callRegistersVia<s32>(k3_00AA5A00, 0xAA5A00, self, edx_); }
inline GeneratedModel* GuiLayout_CreateWidgetOfType(Word self, Word edx_) { return callRegisters<GeneratedModel*>(0xAA6560, self, edx_); }
inline Object_17* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_17*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_RecomposeLocalTransform(Word self) { return call<s32>(0xAA7220, self); }
inline s32 GuiWidget_DetachChild(Word self, Word a1) { return call<s32>(0xAA83A0, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return call<s32>(0xAA9520, self, {a1}); }
inline s32 STL_sort_loop(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAAA480, self, edx_, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline Object_27* Node_GetNameHeader(Word self) { return call<Object_27*>(0xB6D800, self); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return call<Node*>(0xB75030, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
}
}
