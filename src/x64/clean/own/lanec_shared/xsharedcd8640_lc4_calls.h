// xsharedcd8640_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8640_lc4_types.h"

namespace game::xsharedcd8640_lc4 {
constexpr u32 kFunction_CE0F40 = game::exe::fn::shared::fn_CE0F40;
constexpr u32 kText_cOptimizedMatrixAnimation = game::exe::var::text::cOptimizedMatrixAnimation;   // "cOptimizedMatrixAnimation"
inline s32& g_1090210 = global<s32>(game::exe::var::data::sceneResourceType);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceTypeHigh);
inline u8& g_1090428 = global<u8>(game::exe::var::data::data_1090428);
inline s32& g_109042C = global<s32>(game::exe::var::data::data_109042C);
inline s32& g_1090430 = global<s32>(game::exe::var::data::data_1090430);
inline Ref<TypeId>& g_1090434 = global<Ref<TypeId>>(game::exe::var::data::data_1090434);
inline s32& g_1090438 = global<s32>(game::exe::var::data::data_1090438);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
