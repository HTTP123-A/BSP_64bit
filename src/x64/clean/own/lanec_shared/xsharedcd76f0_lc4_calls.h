// xsharedcd76f0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd76f0_lc4_types.h"

namespace game::xsharedcd76f0_lc4 {
constexpr u32 kFunction_CE0B40 = game::exe::fn::shared::fn_CE0B40;
constexpr u32 kText_cGuiClipBox = game::exe::var::text::cGuiClipBox;   // "cGuiClipBox"
inline s32& g_F8BC88 = global<s32>(game::exe::var::menu::nameBaseClassValue);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(game::exe::var::menu::nameClassValue);
inline u8& g_F8C138 = global<u8>(game::exe::var::data::data_F8C138);
inline s32& g_F8C174 = global<s32>(game::exe::var::data::data_F8C174);
inline s32& g_F8C178 = global<s32>(game::exe::var::data::data_F8C178);
inline Ref<TypeId>& g_F8C17C = global<Ref<TypeId>>(game::exe::var::data::data_F8C17C);
inline s32& g_F8C180 = global<s32>(game::exe::var::data::data_F8C180);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return callVia<s32>(k3_00AA8200, game::exe::fn::guiElement::typeIdInit, self); }
inline s32 GuiFrameBoxPool_Construct(Word self) { return callVia<s32>(k3_00ACFF70, game::exe::fn::hud::BSP_GuiFrameBoxPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
