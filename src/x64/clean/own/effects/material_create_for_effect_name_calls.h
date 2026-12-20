#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "material_create_for_effect_name_types.h"

namespace game::effects_material_create_for_effect_name {
inline Ref<Object_3>& g_F8D394 = owners::renderer<Ref<Object_3>>();
namespace exe {
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline s32 Material_ConstructWithEffect(Word self, Word a1) { return callVia<s32>(k3_00B18900, game::exe::fn::render::BSP_Material_ConstructWithEffect, self, {a1}); }
}
}
