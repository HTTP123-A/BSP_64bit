// xsharedcd8530_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8530_lc4_types.h"

namespace game::xsharedcd8530_lc4 {
constexpr u32 kFunction_CE0F10 = game::exe::fn::shared::fn_CE0F10;
constexpr u32 kText_cQuadTreeNode = game::exe::var::text::cQuadTreeNode;   // "cQuadTreeNode"
inline s32& g_108FF90 = global<s32>(game::exe::var::describeType::base);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(game::exe::var::data::data_108FF94);
inline u8& g_10903DC = global<u8>(game::exe::var::data::data_10903DC);
inline s32& g_10903E0 = global<s32>(game::exe::var::data::data_10903E0);
inline s32& g_10903E4 = global<s32>(game::exe::var::data::data_10903E4);
inline Ref<TypeId>& g_10903E8 = global<Ref<TypeId>>(game::exe::var::data::data_10903E8);
inline s32& g_10903EC = global<s32>(game::exe::var::data::data_10903EC);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return callVia<s32>(k3_00B6F110, game::exe::fn::typeInfo::initialize3dNode, self); }
inline s32 Mit_PoolAllocator_404_32_Construct(Word self) { return callVia<s32>(k3_00B90680, game::exe::fn::other::Mit_PoolAllocator_404_32_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
