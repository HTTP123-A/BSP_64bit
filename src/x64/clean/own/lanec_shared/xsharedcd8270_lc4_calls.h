// xsharedcd8270_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8270_lc4_types.h"

namespace game::xsharedcd8270_lc4 {
constexpr u32 kText_cCameraResource = game::exe::var::text::cCameraResource;   // "cCameraResource"
constexpr u32 kText_cSceneResource = game::exe::var::text::cSceneResource;   // "cSceneResource"
inline u8& g_109020C = global<u8>(game::exe::var::data::data_109020C);
inline s32& g_1090210 = global<s32>(game::exe::var::data::sceneResourceType);
inline Ref<TypeId>& g_1090214 = global<Ref<TypeId>>(game::exe::var::data::sceneResourceTypeHigh);
inline s32& g_1090218 = global<s32>(game::exe::var::data::data_1090218);
inline u8& g_1090266 = global<u8>(game::exe::var::data::data_1090266);
inline s32& g_1090288 = global<s32>(game::exe::var::data::data_1090288);
inline s32& g_109028C = global<s32>(game::exe::var::data::data_109028C);
inline Ref<TypeId>& g_1090290 = global<Ref<TypeId>>(game::exe::var::data::data_1090290);
inline s32& g_1090294 = global<s32>(game::exe::var::data::data_1090294);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(game::exe::var::scene::rootTypeId);
namespace exe {
inline s32 InitializeSceneResource(Word self) { return callVia<s32>(k3_00B869C0, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
