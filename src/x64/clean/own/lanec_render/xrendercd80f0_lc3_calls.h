// xrendercd80f0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrendercd80f0_lc3_types.h"

namespace game::xrendercd80f0_lc3 {
constexpr u32 kText_cDirectionalLight = game::exe::var::text::cDirectionalLight;   // "cDirectionalLight"
constexpr u32 kText_cLight = game::exe::var::text::cLight;   // "cLight"
constexpr u32 kText_cPointLight = game::exe::var::text::cPointLight;   // "cPointLight"
inline Ref<TypeId>& g_108FF90 = global<Ref<TypeId>>(game::exe::var::describeType::base);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(game::exe::var::data::data_108FF94);
inline u8& g_109010D = global<u8>(game::exe::var::data::data_109010D);
inline u8& g_109010E = global<u8>(game::exe::var::data::data_109010E);
inline u8& g_109010F = global<u8>(game::exe::var::data::data_109010F);
inline s32& g_109018C = global<s32>(game::exe::var::render::lightType);
inline Ref<TypeId>& g_1090190 = global<Ref<TypeId>>(game::exe::var::data::data_1090190);
inline Ref<TypeId>& g_1090194 = global<Ref<TypeId>>(game::exe::var::data::data_1090194);
inline s32& g_1090198 = global<s32>(game::exe::var::render::lightName);
inline s32& g_109019C = global<s32>(game::exe::var::render::sunType);
inline s32& g_10901A0 = global<s32>(game::exe::var::data::data_10901A0);
inline Ref<TypeId>& g_10901A4 = global<Ref<TypeId>>(game::exe::var::data::data_10901A4);
inline Ref<TypeId>& g_10901A8 = global<Ref<TypeId>>(game::exe::var::data::data_10901A8);
inline s32& g_10901AC = global<s32>(game::exe::var::render::sunName);
inline s32& g_10901B0 = global<s32>(game::exe::var::render::pointType);
inline s32& g_10901B4 = global<s32>(game::exe::var::data::data_10901B4);
inline Ref<TypeId>& g_10901B8 = global<Ref<TypeId>>(game::exe::var::data::data_10901B8);
inline Ref<TypeId>& g_10901BC = global<Ref<TypeId>>(game::exe::var::data::data_10901BC);
inline s32& g_10901C0 = global<s32>(game::exe::var::render::pointName);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return callVia<s32>(k3_00B6F110, game::exe::fn::typeInfo::initialize3dNode, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
