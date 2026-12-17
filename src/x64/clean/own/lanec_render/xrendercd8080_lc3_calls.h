// xrendercd8080_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrendercd8080_lc3_types.h"

namespace game::xrendercd8080_lc3 {
constexpr u32 kFunction_DirectionalLightPool_AtExitDestroy = game::exe::fn::render::BSP_DirectionalLightPool_AtExitDestroy;
constexpr u32 kText_cLight = game::exe::var::text::cLight;   // "cLight"
inline s32& g_108FF90 = global<s32>(game::exe::var::describeType::base);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(game::exe::var::data::data_108FF94);
inline u8& g_109010D = global<u8>(game::exe::var::data::data_109010D);
inline s32& g_109018C = global<s32>(game::exe::var::render::lightType);
inline s32& g_1090190 = global<s32>(game::exe::var::data::data_1090190);
inline Ref<TypeId>& g_1090194 = global<Ref<TypeId>>(game::exe::var::data::data_1090194);
inline s32& g_1090198 = global<s32>(game::exe::var::render::lightName);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return callVia<s32>(k3_00B6F110, game::exe::fn::typeInfo::initialize3dNode, self); }
inline s32 DirectionalLightPool_Construct(Word self) { return callVia<s32>(k3_00B7B940, game::exe::fn::render::BSP_DirectionalLightPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
