#pragma once
#include "../generated_shared_layouts/xlayout77f090e_calls.h"

namespace game::xlayout77f090e::exe {
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return callVia<u8*>(k3_0077EDF0, game::exe::fn::role::toBeShown, self, {a1}); }
inline s32 UnitSetRole(Word self, Word a1) { return callVia<s32>(k3_009278A0, game::exe::fn::other::BSP_UnitSetRole, self, {a1}); }
}
