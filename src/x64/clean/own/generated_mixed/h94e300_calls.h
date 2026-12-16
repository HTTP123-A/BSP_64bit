#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h94e300_types.h"

namespace game::h94e300 {
constexpr u32 kTable___TOrderedMapElement_PBDVZString_iostdnet = game::exe::var::rdata::rdata_D25198;   // table of functions
namespace exe {
inline bool function_A53210(Word self) { return call<bool>(game::exe::fn::other::fn_A53210, self); }
inline s32 function_94CB50(Word self, Word a1, Word a2) { return callVia<s32>(k3_0094CB50, game::exe::fn::shared::fn_94CB50, self, {a1, a2}); }
inline s32 function_94DC40(Word self, Word a1) { return callVia<s32>(k3_0094DC40, game::exe::fn::shared::fn_94DC40, self, {a1}); }
}
}
