#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h991d60_types.h"

namespace game::h991d60 {
constexpr u32 kText_bad_cast = game::exe::var::text::bad_cast;   // "bad cast"
inline Ref<Facet>& g_F8A2F0 = global<Ref<Facet>>(game::exe::var::data::data_F8A2F0);
inline u32& g_F8A2F4 = global<u32>(game::exe::var::data::data_F8A2F4);
inline u32& g_109DCB8 = global<u32>(game::exe::var::data::data_109DCB8);
namespace exe {
inline void function_98D9C0(Word self) { callVia<u32>(k3_0098D9C0, game::exe::fn::render::fn_98D9C0, self); }
inline s32 std_facet_Getcat(Word a1) { return callVia<s32>(k3_009919D0, game::exe::fn::other::std_facet_Getcat_009919d0, 0, {a1}); }
inline void function_BF5993(Word self, Word a1) { call(game::exe::fn::other::fn_BF5993, self, {a1}); }
inline void function_BF59B4(Word self) { call(game::exe::fn::other::fn_BF59B4, self); }
inline FacetTable* function_BF5ACC() { return call<FacetTable*>(game::exe::fn::other::fn_BF5ACC, 0); }
inline void function_BF5BC4(Word a1) { call(game::exe::fn::other::fn_BF5BC4, 0, {a1}); }
inline void function_BF6477(Word self, Word a1) { call(game::exe::fn::other::fn_BF6477, self, {a1}); }
inline void throwException(Word a1, Word a2) { call(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
}
}
