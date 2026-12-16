// xmenua9da60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua9da60e_types.h"

namespace game::xmenua9da60e {
constexpr u32 kText_AutoControl = 0xD5BBCC;   // "AutoControl"
constexpr u32 kText_CenterVertical = 0xD5BBBC;   // "CenterVertical"
constexpr u32 kText_DontMoveTheItems = 0xD5BBD8;   // "DontMoveTheItems"
constexpr u32 kText_HeightPlus = 0xD5BBB0;   // "HeightPlus"
constexpr u32 kText_Items = 0xD5BBA8;   // "Items"
constexpr u32 kText_LineDistance = 0xD0D938;   // "LineDistance"
constexpr u32 kText_NewHighlightIndex = 0xD5BCAC;   // "NewHighlightIndex"
inline Ref<Object_23>& g_E1AE90 = global<Ref<Object_23>>(0xE1AE90);
namespace exe {
inline s32 function_A9AF90(Word self, Word a1, Word a2) { return call<s32>(0xA9AF90, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiListbox_RebuildPage(Word self) { return call<s32>(0xA9D870, self); }
inline s32 Localization_UppercaseCodeUnit(Word self, Word a1) { return callVia<s32>(k3_00A9EBA0, 0xA9EBA0, self, {a1}); }
inline s32 StringMap_Find(Word self, Word eax_, Word a1) { return callWith<s32>(0xA9EC70, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Localization* WideString_FindFirstOf(Word self, Word a1, Word a2) { return callVia<Localization*>(k3_00A9EF60, 0xA9EF60, self, {a1, a2}); }
inline Object_16* function_A9F060(Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_00A9F060, 0xA9F060, 0, {a1, a2, a3}); }
inline s32 function_A9F080(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9F080, 0xA9F080, 0, {a1, a2, a3}); }
inline Object_16* function_A9F400(Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_00A9F400, 0xA9F400, 0, {a1, a2, a3}); }
inline u32 function_A9F430(Word a1, Word a2, Word a3) { return callVia<u32>(k3_00A9F430, 0xA9F430, 0, {a1, a2, a3}); }
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return call<s32>(0xA9FAD0, self, {a1, a2}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetPathAsString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xB692C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<SizedStoragePool*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 wcscspn(Word a1, Word a2) { return call<s32>(0xC0382C, 0, {a1, a2}); }
inline s32 function_C0391C(Word a1) { return call<s32>(0xC0391C, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, 0x436430, self); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
inline s32 WideString_Assign(Word self, Word a1) { return callVia<s32>(k3_004C5E20, 0x4C5E20, self, {a1}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline s32 function_567EE0(Word self) { return callVia<s32>(k3_00567EE0, 0x567EE0, self); }
inline s32 WideString_Append(Word self, Word a1) { return callVia<s32>(k3_005CF090, 0x5CF090, self, {a1}); }
inline WideString* WideString_Concat(Word self, Word a1, Word a2) { return callVia<WideString*>(k3_005CF570, 0x5CF570, self, {a1, a2}); }
inline s32 function_73C340() { return callVia<s32>(k3_0073C340, 0x73C340, 0); }
inline WideString* WideString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<WideString*>(k3_00770E50, 0x770E50, self, {a1, a2, a3}); }
}
}
