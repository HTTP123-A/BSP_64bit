// xmenua9e400m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua9e400m_types.h"

namespace game::xmenua9e400m {
constexpr u32 kText_AutoControl = 0xD5BBCC;   // "AutoControl"
constexpr u32 kText_CenterVertical = 0xD5BBBC;   // "CenterVertical"
constexpr u32 kText_DontMoveTheItems = 0xD5BBD8;   // "DontMoveTheItems"
constexpr u32 kText_HeightPlus = 0xD5BBB0;   // "HeightPlus"
constexpr u32 kText_Items = 0xD5BBA8;   // "Items"
constexpr u32 kText_LineDistance = 0xD0D938;   // "LineDistance"
constexpr u32 kText_NewHighlightIndex = 0xD5BCAC;   // "NewHighlightIndex"
namespace exe {
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
}
}
