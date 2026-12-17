// xshared746e65m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared746e65m_types.h"

namespace game::xshared746e65m {
constexpr u32 kText_kemeny = game::exe::var::text::kemeny;   // "kemeny"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_4* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, game::exe::fn::other::BSP_PointsArray_ReserveCapacity, self, {a1}); }
inline s32 VehicleClass_BindModelData(Word self) { return callVia<s32>(k3_0095F500, game::exe::fn::models::BSP_VehicleClass_BindModelData, self); }
}
}
