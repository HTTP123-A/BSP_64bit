// xmenua97140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua97140e_types.h"

namespace game::xmenua97140e {
constexpr u32 kTable_TextListenerBase = game::exe::var::rdata::rdata_D5B708;   // table of functions
constexpr u32 kText_AutoControl = game::exe::var::text::AutoControl;   // "AutoControl"
constexpr u32 kText_CenterVertical = game::exe::var::text::CenterVertical;   // "CenterVertical"
constexpr u32 kText_DontMoveTheItems = game::exe::var::text::DontMoveTheItems;   // "DontMoveTheItems"
constexpr u32 kText_HeightPlus = game::exe::var::text::HeightPlus;   // "HeightPlus"
constexpr u32 kText_Items = game::exe::var::text::Items;   // "Items"
constexpr u32 kText_LineDistance = game::exe::var::text::LineDistance;   // "LineDistance"
namespace exe {
inline Object_4* function_A964D0() { return callVia<Object_4*>(k3_00A964D0, game::exe::fn::other::fn_A964D0, 0); }
inline s32 function_A96FB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A96FB0, game::exe::fn::other::fn_A96FB0, self, {a1, a2, a3, a4, a5}); }
inline Object_13* function_A974D0(Word self) { return callVia<Object_13*>(k3_00A974D0, game::exe::fn::menu::fn_A974D0, self); }
inline Object_13* function_A97790(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_13*>(k3_00A97790, game::exe::fn::menu::fn_A97790, self, edx_, {a1, a2, a3, a4}); }
inline Object_13* function_A97850(Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00A97850, game::exe::fn::menu::fn_A97850, 0, {a1, a2, a3}); }
inline s32 function_A97880(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A97880, game::exe::fn::guids::put, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A979C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A979C0, game::exe::fn::other::fn_A979C0, 0, {a1, a2, a3}); }
inline Object_13* function_A97A20(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00A97A20, game::exe::fn::menu::fn_A97A20, self, {a1, a2, a3}); }
inline Object_13* function_A97AD0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00A97AD0, game::exe::fn::other::fn_A97AD0, self, {a1, a2, a3}); }
inline s32 function_A97B90() { return callVia<s32>(k3_00A97B90, game::exe::fn::menu::fn_A97B90, 0); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
