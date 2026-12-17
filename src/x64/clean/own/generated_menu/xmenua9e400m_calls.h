// xmenua9e400m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua9e400m_types.h"

namespace game::xmenua9e400m {
constexpr u32 kText_AutoControl = game::exe::var::text::AutoControl;   // "AutoControl"
constexpr u32 kText_CenterVertical = game::exe::var::text::CenterVertical;   // "CenterVertical"
constexpr u32 kText_DontMoveTheItems = game::exe::var::text::DontMoveTheItems;   // "DontMoveTheItems"
constexpr u32 kText_HeightPlus = game::exe::var::text::HeightPlus;   // "HeightPlus"
constexpr u32 kText_Items = game::exe::var::text::Items;   // "Items"
constexpr u32 kText_LineDistance = game::exe::var::text::LineDistance;   // "LineDistance"
constexpr u32 kText_NewHighlightIndex = game::exe::var::text::NewHighlightIndex;   // "NewHighlightIndex"
namespace exe {
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004954F0, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, self, {a1, a2, a3, a4, a5}); }
}
}
