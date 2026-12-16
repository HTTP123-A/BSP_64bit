// xscenecd82f0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd82f0_lc3_types.h"

namespace game::xscenecd82f0_lc3 {
constexpr u32 kText_cAnimationResource = game::exe::var::text::cAnimationResource;   // "cAnimationResource"
constexpr u32 kText_cBoneResource = game::exe::var::text::cBoneResource;   // "cBoneResource"
inline s32& g_1090210 = global<s32>(game::exe::var::data::sceneResourceType);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceTypeHigh);
inline u8& g_1090264 = global<u8>(game::exe::var::data::data_1090264);
inline u8& g_1090265 = global<u8>(game::exe::var::data::data_1090265);
inline s32& g_1090268 = global<s32>(game::exe::var::data::data_1090268);
inline s32& g_109026C = global<s32>(game::exe::var::data::data_109026C);
inline Ref<TypeId>& g_1090270 = global<Ref<TypeId>>(game::exe::var::data::data_1090270);
inline s32& g_1090274 = global<s32>(game::exe::var::data::data_1090274);
inline s32& g_1090278 = global<s32>(game::exe::var::data::data_1090278);
inline s32& g_109027C = global<s32>(game::exe::var::data::data_109027C);
inline Ref<TypeId>& g_1090280 = global<Ref<TypeId>>(game::exe::var::data::data_1090280);
inline s32& g_1090284 = global<s32>(game::exe::var::data::data_1090284);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
