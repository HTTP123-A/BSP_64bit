#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_991610_types.h"

namespace game::scene_function_991610 {

namespace exe {
inline s32 function_98DD80(Word self, Word a1) { return callVia<s32>(k3_0098DD80, game::exe::fn::render::fn_98DD80, self, {a1}); }
inline Facet* std_use_facet(Word a1) { return callVia<Facet*>(k3_009911F0, game::exe::fn::other::std_use_facet_009911f0, 0, {a1}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_BF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(game::exe::fn::other::fn_BF59B4, self); }
}
}
