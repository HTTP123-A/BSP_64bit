#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h535320_types.h"

namespace game::h535320 {
inline Ref<Object_3>& g_F8D394 = global<Ref<Object_3>>(game::exe::var::mission::renderer);
namespace exe {
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline s32 Material_ConstructWithEffect(Word self, Word a1) { return callVia<s32>(k3_00B18900, game::exe::fn::render::BSP_Material_ConstructWithEffect, self, {a1}); }
}
}
