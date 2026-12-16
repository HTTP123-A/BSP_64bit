// xsharedcd74b0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd74b0_lc4_types.h"

namespace game::xsharedcd74b0_lc4 {
constexpr u32 kFunction_CE0AF0 = game::exe::fn::shared::fn_CE0AF0;
constexpr u32 kText_cGuiProgressbar = game::exe::var::text::cGuiProgressbar;   // "cGuiProgressbar"
inline s32& g_F8BDD8 = global<s32>(game::exe::var::menu::nameIconAtStartValue);
inline Ref<TypeId>& g_F8BDDC = global<Ref<TypeId>>(game::exe::var::data::data_F8BDDC);
inline s32& g_F8BDE0 = global<s32>(game::exe::var::data::data_F8BDE0);
inline u8& g_F8BFE8 = global<u8>(game::exe::var::data::data_F8BFE8);
inline s32& g_F8BFEC = global<s32>(game::exe::var::data::data_F8BFEC);
inline s32& g_F8BFF0 = global<s32>(game::exe::var::data::data_F8BFF0);
inline Ref<TypeId>& g_F8BFF4 = global<Ref<TypeId>>(game::exe::var::data::data_F8BFF4);
inline s32& g_F8BFF8 = global<s32>(game::exe::var::data::data_F8BFF8);
inline s32& g_F8BFFC = global<s32>(game::exe::var::data::data_F8BFFC);
namespace exe {
inline s32 GuiIcon_TypeIdInit(Word self) { return callVia<s32>(k3_00AB3180, game::exe::fn::hud::BSP_GuiIcon_TypeIdInit, self); }
inline s32 GuiScrollbarPool_Construct(Word self) { return callVia<s32>(k3_00AC8240, game::exe::fn::hud::BSP_GuiScrollbarPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
