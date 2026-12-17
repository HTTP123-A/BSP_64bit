#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h70b330_types.h"

namespace game::h70b330 {
constexpr u32 kText_gunvc_mvfm = game::exe::var::text::gunvc_mvfm;   // "gunvc.mvfm"
inline Ref<Object_7>& g_F8D394 = global<Ref<Object_7>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 GameGrid_CopyDescriptor(Word self, Word a1) { return callVia<s32>(k3_00709C90, game::exe::fn::script::BSP_GameGrid_CopyDescriptor, self, {a1}); }
inline s32 GameGrid_CalculateNormals(Word self) { return callVia<s32>(k3_00709CF0, game::exe::fn::other::BSP_GameGrid_CalculateNormals, self); }
}
}
