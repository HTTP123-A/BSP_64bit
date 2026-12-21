#pragma once
#include "../generated_shared_layouts/xlayout4c5f10e_calls.h"

namespace game::xlayout4c5f10e::exe {
inline s32 LocalisedEntry_Assign(Word self, Word a1) { return callVia<s32>(k3_004C9220, game::exe::fn::other::BSP_LocalisedEntry_Assign, self, {a1}); }
}
