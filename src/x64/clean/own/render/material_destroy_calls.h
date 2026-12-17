#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "material_destroy_types.h"

namespace game::render_material_destroy {
inline s32& g_F8D408 = global<s32>(game::exe::var::data::data_F8D408);
inline Ref<Ref<Object_7>>& g_F8D40C = global<Ref<Ref<Object_7>>>(game::exe::var::data::data_F8D40C);
inline u32& g_F8D418 = global<u32>(game::exe::var::data::data_F8D418);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
}
}
