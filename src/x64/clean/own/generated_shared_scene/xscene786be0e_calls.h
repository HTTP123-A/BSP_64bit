#pragma once
#include "../generated_shared_layouts/xlayout786be0e_calls.h"

namespace game::xlayout786be0e::exe {
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0077EED0, game::exe::fn::ordnance::construct, self, {a1}); }
}
