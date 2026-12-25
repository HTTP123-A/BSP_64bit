// xmenua9da60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua9da60e_types.h"

namespace game::xmenua9da60e {
constexpr u32 kText_AutoControl = game::exe::var::text::AutoControl;   // "AutoControl"
constexpr u32 kText_CenterVertical = game::exe::var::text::CenterVertical;   // "CenterVertical"
constexpr u32 kText_DontMoveTheItems = game::exe::var::text::DontMoveTheItems;   // "DontMoveTheItems"
constexpr u32 kText_HeightPlus = game::exe::var::text::HeightPlus;   // "HeightPlus"
constexpr u32 kText_Items = game::exe::var::text::Items;   // "Items"
constexpr u32 kText_LineDistance = game::exe::var::text::LineDistance;   // "LineDistance"
constexpr u32 kText_NewHighlightIndex = game::exe::var::text::NewHighlightIndex;   // "NewHighlightIndex"
inline Ref<Object_23>& g_E1AE90 = global<Ref<Object_23>>(game::exe::var::data::data_E1AE90);
namespace exe {
inline s32 function_A9AF90(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9AF90, game::exe::fn::menu::fn_A9AF90, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiListbox_RebuildPage(Word self) { return callVia<s32>(k3_00A9D870, game::exe::fn::hud::BSP_GuiListbox_RebuildPage, self); }
inline s32 Localization_UppercaseCodeUnit(Word self, Word a1) { return callVia<s32>(k3_00A9EBA0, game::exe::fn::other::BSP_Localization_UppercaseCodeUnit, self, {a1}); }
inline s32 StringMap_Find(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_StringMap_Find, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Localization* WideString_FindFirstOf(Word self, Word a1, Word a2) { return callVia<Localization*>(k3_00A9EF60, game::exe::fn::other::BSP_WideString_FindFirstOf, self, {a1, a2}); }
inline Object_16* function_A9F060(Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_00A9F060, game::exe::fn::menu::fn_A9F060, 0, {a1, a2, a3}); }
inline s32 function_A9F080(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9F080, game::exe::fn::menu::fn_A9F080, 0, {a1, a2, a3}); }
inline Object_16* function_A9F400(Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_00A9F400, game::exe::fn::menu::fn_A9F400, 0, {a1, a2, a3}); }
inline u32 function_A9F430(Word a1, Word a2, Word a3) { return callVia<u32>(k3_00A9F430, game::exe::fn::menu::fn_A9F430, 0, {a1, a2, a3}); }
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9FAD0, game::exe::fn::mission::translate, self, {a1, a2}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetPathAsString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_LuaObject_GetPathAsString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<SizedStoragePool*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 wcscspn(Word a1, Word a2) { return callVia<s32>(k3_00C0382C, game::exe::fn::other::wcscspn, 0, {a1, a2}); }
inline s32 function_C0391C(Word a1) { return call<s32>(game::exe::fn::other::upperCaseOfRuntime, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, game::exe::fn::other::BSP_WideString_Destruct, self); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004954F0, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, self, {a1, a2, a3, a4, a5}); }
inline s32 WideString_Assign(Word self, Word a1) { return callVia<s32>(k3_004C5E20, game::exe::fn::menu::assignWide, self, {a1}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 function_567EE0(Word self) { return callVia<s32>(k3_00567EE0, game::exe::fn::text::allocateWideCharacters, self); }
inline s32 WideString_Append(Word self, Word a1) { return callVia<s32>(k3_005CF090, game::exe::fn::other::BSP_WideString_Append, self, {a1}); }
inline WideString* WideString_Concat(Word self, Word a1, Word a2) { return callVia<WideString*>(k3_005CF570, game::exe::fn::other::BSP_WideString_Concat, self, {a1, a2}); }
inline s32 function_73C340() { return callVia<s32>(k3_0073C340, game::exe::fn::menu::fn_73C340, 0); }
inline WideString* WideString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<WideString*>(k3_00770E50, game::exe::fn::other::BSP_WideString_Substring, self, {a1, a2, a3}); }
}
}
