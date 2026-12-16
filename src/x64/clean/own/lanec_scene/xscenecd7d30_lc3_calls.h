// xscenecd7d30_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd7d30_lc3_types.h"

namespace game::xscenecd7d30_lc3 {
constexpr u32 kText_c3dNode = game::exe::var::scene::textC3dNode;   // "c3dNode"
constexpr u32 kText_cCamera = game::exe::var::text::cCamera;   // "cCamera"
inline u8& g_108FF54 = global<u8>(game::exe::var::describeType::made);
inline s32& g_108FF90 = global<s32>(game::exe::var::describeType::base);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(game::exe::var::data::data_108FF94);
inline s32& g_108FF98 = global<s32>(game::exe::var::data::data_108FF98);
inline u8& g_108FF9C = global<u8>(game::exe::var::data::data_108FF9C);
inline s32& g_108FFA0 = global<s32>(game::exe::var::data::data_108FFA0);
inline s32& g_108FFA4 = global<s32>(game::exe::var::data::data_108FFA4);
inline Ref<TypeId>& g_108FFA8 = global<Ref<TypeId>>(game::exe::var::data::data_108FFA8);
inline s32& g_108FFAC = global<s32>(game::exe::var::data::data_108FFAC);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(game::exe::var::scene::rootTypeId);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return callVia<s32>(k3_00B6F110, game::exe::fn::typeInfo::initialize3dNode, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
