// xsharedcd8410_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8410_lc4_types.h"

namespace game::xsharedcd8410_lc4 {
constexpr u32 kText_cGroupParamsResource = game::exe::var::text::cGroupParamsResource;   // "cGroupParamsResource"
inline s32& g_1090210 = global<s32>(game::exe::var::data::sceneResourceType);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceTypeHigh);
inline u8& g_10902E0 = global<u8>(game::exe::var::data::data_10902E0);
inline s32& g_10902E4 = global<s32>(game::exe::var::data::data_10902E4);
inline s32& g_10902E8 = global<s32>(game::exe::var::data::data_10902E8);
inline Ref<TypeId>& g_10902EC = global<Ref<TypeId>>(game::exe::var::data::data_10902EC);
inline s32& g_10902F0 = global<s32>(game::exe::var::data::data_10902F0);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
