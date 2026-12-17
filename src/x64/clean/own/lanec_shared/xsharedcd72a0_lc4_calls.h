// xsharedcd72a0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd72a0_lc4_types.h"

namespace game::xsharedcd72a0_lc4 {
constexpr u32 kText_cGuiCurve = game::exe::var::text::cGuiCurve;   // "cGuiCurve"
inline s32& g_F8BC88 = global<s32>(game::exe::var::menu::nameBaseClassValue);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(game::exe::var::menu::nameClassValue);
inline u8& g_F8BE58 = global<u8>(game::exe::var::data::data_F8BE58);
inline s32& g_F8BE94 = global<s32>(game::exe::var::data::guiCurveTypes);
inline s32& g_F8BE98 = global<s32>(game::exe::var::data::data_F8BE98);
inline Ref<TypeId>& g_F8BE9C = global<Ref<TypeId>>(game::exe::var::data::data_F8BE9C);
inline s32& g_F8BEA0 = global<s32>(game::exe::var::data::guiCurveTypesEnd);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return callVia<s32>(k3_00AA8200, game::exe::fn::guiElement::typeIdInit, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
