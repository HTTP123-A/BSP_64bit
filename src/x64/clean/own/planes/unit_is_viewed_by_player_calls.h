#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "unit_is_viewed_by_player_types.h"

namespace game::planes_unit_is_viewed_by_player {
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(game::exe::var::playerObject);
inline Ref<Object_2>& g_E198C4 = global<Ref<Object_2>>(game::exe::var::view);
namespace exe {
inline Unit* Unit_CastIfClassFlag0F(Word self) { return callVia<Unit*>(k3_004BEAD0, game::exe::fn::other::BSP_Unit_CastIfClassFlag0F, self); }
inline Unit* function_78E470(Word self) { return callVia<Unit*>(k3_0078E470, game::exe::fn::menu::fn_78E470, self); }
inline bool function_798C30(Word self, Word a1) { return callVia<bool>(k3_00798C30, game::exe::fn::planes::fn_798C30, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
