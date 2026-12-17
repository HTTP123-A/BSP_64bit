// xsharedcd72f0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd72f0_lc4_types.h"

namespace game::xsharedcd72f0_lc4 {
constexpr u32 kFunction_CE0AB0 = game::exe::fn::shared::fn_CE0AB0;
constexpr u32 kText_cGuiSection = game::exe::var::text::cGuiSection;   // "cGuiSection"
inline s32& g_F8BC88 = global<s32>(game::exe::var::menu::nameBaseClassValue);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(game::exe::var::menu::nameClassValue);
inline u8& g_F8BEA8 = global<u8>(game::exe::var::data::data_F8BEA8);
inline s32& g_F8BEE4 = global<s32>(game::exe::var::data::data_F8BEE4);
inline s32& g_F8BEE8 = global<s32>(game::exe::var::data::data_F8BEE8);
inline Ref<TypeId>& g_F8BEEC = global<Ref<TypeId>>(game::exe::var::data::data_F8BEEC);
inline s32& g_F8BEF0 = global<s32>(game::exe::var::data::data_F8BEF0);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return callVia<s32>(k3_00AA8200, game::exe::fn::guiElement::typeIdInit, self); }
inline s32 GuiSectionPool_Construct(Word self) { return callVia<s32>(k3_00ABEE60, game::exe::fn::hud::BSP_GuiSectionPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
