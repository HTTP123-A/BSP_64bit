// xscenecd87b0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd87b0_lc3_types.h"

namespace game::xscenecd87b0_lc3 {
constexpr u32 kText_cMatrixIndexedMeshResource = game::exe::var::text::cMatrixIndexedMeshResource;   // "cMatrixIndexedMeshResource"
constexpr u32 kText_cRenderMeshResource = game::exe::var::text::cRenderMeshResource;   // "cRenderMeshResource"
inline Ref<TypeId>& g_1090210 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceType);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceTypeHigh);
inline u8& g_1090440 = global<u8>(game::exe::var::data::data_1090440);
inline u8& g_1090442 = global<u8>(game::exe::var::data::data_1090442);
inline s32& g_1090444 = global<s32>(game::exe::var::data::meshResourceType);
inline Ref<TypeId>& g_1090448 = global<Ref<TypeId>>(game::exe::var::data::data_1090448);
inline Ref<TypeId>& g_109044C = global<Ref<TypeId>>(game::exe::var::data::data_109044C);
inline s32& g_1090450 = global<s32>(game::exe::var::data::data_1090450);
inline s32& g_1090468 = global<s32>(game::exe::var::data::data_1090468);
inline s32& g_109046C = global<s32>(game::exe::var::data::data_109046C);
inline Ref<TypeId>& g_1090470 = global<Ref<TypeId>>(game::exe::var::data::data_1090470);
inline Ref<TypeId>& g_1090474 = global<Ref<TypeId>>(game::exe::var::data::data_1090474);
inline s32& g_1090478 = global<s32>(game::exe::var::data::data_1090478);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
