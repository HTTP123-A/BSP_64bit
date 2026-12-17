// xsharedcd7460_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7460_lc4_types.h"

namespace game::xsharedcd7460_lc4 {
constexpr u32 kText_cGuiGroup = game::exe::var::text::cGuiGroup;   // "cGuiGroup"
inline s32& g_F8BC88 = global<s32>(game::exe::var::menu::nameBaseClassValue);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(game::exe::var::menu::nameClassValue);
inline u8& g_F8BF9C = global<u8>(game::exe::var::data::data_F8BF9C);
inline s32& g_F8BFD8 = global<s32>(game::exe::var::data::data_F8BFD8);
inline s32& g_F8BFDC = global<s32>(game::exe::var::data::data_F8BFDC);
inline Ref<TypeId>& g_F8BFE0 = global<Ref<TypeId>>(game::exe::var::data::data_F8BFE0);
inline s32& g_F8BFE4 = global<s32>(game::exe::var::data::data_F8BFE4);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return callVia<s32>(k3_00AA8200, game::exe::fn::guiElement::typeIdInit, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
