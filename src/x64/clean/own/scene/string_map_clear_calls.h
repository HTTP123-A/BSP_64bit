#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "string_map_clear_types.h"

namespace game::scene_string_map_clear {
inline s32& g_E176B0 = global<s32>(game::exe::var::data::data_E176B0);
inline Ref<Ref<NodeBlock>>& g_E176B4 = global<Ref<Ref<NodeBlock>>>(game::exe::var::data::data_E176B4);
inline u32& g_E176C0 = global<u32>(game::exe::var::data::data_E176C0);
namespace exe {
inline void StringMapNode_DestroyPayloads(Word self) { callVia<u32>(k3_00737CE0, game::exe::fn::weapons::BSP_StringMapNode_DestroyPayloads, self); }
}
}
