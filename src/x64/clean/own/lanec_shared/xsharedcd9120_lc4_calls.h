// xsharedcd9120_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd9120_lc4_types.h"

namespace game::xsharedcd9120_lc4 {
constexpr u32 kText_cShaderAnimTextureSource = game::exe::var::text::cShaderAnimTextureSource;   // "cShaderAnimTextureSource"
constexpr u32 kText_cShaderTextureSource = game::exe::var::text::cShaderTextureSource;   // "cShaderTextureSource"
inline Ref<TypeId>& g_F8D428 = global<Ref<TypeId>>(game::exe::var::data::sceneTypes);
inline Ref<TypeId>& g_F8D42C = global<Ref<TypeId>>(game::exe::var::data::data_F8D42C);
inline u8& g_109E9C0 = global<u8>(game::exe::var::data::data_109E9C0);
inline u8& g_109E9C1 = global<u8>(game::exe::var::data::data_109E9C1);
inline s32& g_109E9C4 = global<s32>(game::exe::var::data::data_109E9C4);
inline Ref<TypeId>& g_109E9C8 = global<Ref<TypeId>>(game::exe::var::data::data_109E9C8);
inline Ref<TypeId>& g_109E9CC = global<Ref<TypeId>>(game::exe::var::data::data_109E9CC);
inline s32& g_109E9D0 = global<s32>(game::exe::var::data::data_109E9D0);
inline s32& g_109E9D4 = global<s32>(game::exe::var::ocean::firstType);
inline s32& g_109E9D8 = global<s32>(game::exe::var::data::data_109E9D8);
inline Ref<TypeId>& g_109E9DC = global<Ref<TypeId>>(game::exe::var::data::data_109E9DC);
inline Ref<TypeId>& g_109E9E0 = global<Ref<TypeId>>(game::exe::var::data::data_109E9E0);
inline s32& g_109E9E4 = global<s32>(game::exe::var::ocean::endType);
inline s32& g_109EA00 = global<s32>(game::exe::var::data::data_109EA00);
inline s32& g_109EA04 = global<s32>(game::exe::var::data::data_109EA04);
inline s32& g_109EA08 = global<s32>(game::exe::var::data::data_109EA08);
namespace exe {
inline s32 TypeInfo_InitializeShaderDataSource(Word self) { return callVia<s32>(k3_00B19C70, game::exe::fn::render::BSP_TypeInfo_InitializeShaderDataSource, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
