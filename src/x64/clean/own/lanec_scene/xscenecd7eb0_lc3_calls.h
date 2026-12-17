// xscenecd7eb0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd7eb0_lc3_types.h"

namespace game::xscenecd7eb0_lc3 {
constexpr u32 kFunction_NativeModelPool_StaticDestroy = game::exe::fn::models::BSP_NativeModelPool_StaticDestroy;
constexpr u32 kText_cDummy = game::exe::var::text::cDummy;   // "cDummy"
inline s32& g_108FF90 = global<s32>(game::exe::var::describeType::base);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(game::exe::var::data::data_108FF94);
inline u8& g_1090031 = global<u8>(game::exe::var::data::data_1090031);
inline s32& g_1090044 = global<s32>(game::exe::var::data::data_1090044);
inline s32& g_1090048 = global<s32>(game::exe::var::data::data_1090048);
inline Ref<TypeId>& g_109004C = global<Ref<TypeId>>(game::exe::var::data::data_109004C);
inline s32& g_1090050 = global<s32>(game::exe::var::data::data_1090050);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return callVia<s32>(k3_00B6F110, game::exe::fn::typeInfo::initialize3dNode, self); }
inline s32 NativeModelPool_Construct(Word self) { return callVia<s32>(k3_00B74B80, game::exe::fn::models::BSP_NativeModelPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
