// xsharedcd75a0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd75a0_lc4_types.h"

namespace game::xsharedcd75a0_lc4 {
constexpr u32 kText_cGuiGrid = game::exe::var::text::cGuiGrid;   // "cGuiGrid"
inline s32& g_F8BC88 = global<s32>(game::exe::var::menu::nameBaseClassValue);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(game::exe::var::menu::nameClassValue);
inline u8& g_F8C04C = global<u8>(game::exe::var::data::data_F8C04C);
inline s32& g_F8C088 = global<s32>(game::exe::var::data::data_F8C088);
inline s32& g_F8C08C = global<s32>(game::exe::var::data::data_F8C08C);
inline Ref<TypeId>& g_F8C090 = global<Ref<TypeId>>(game::exe::var::data::data_F8C090);
inline s32& g_F8C094 = global<s32>(game::exe::var::data::data_F8C094);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return callVia<s32>(k3_00AA8200, game::exe::fn::guiElement::typeIdInit, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
