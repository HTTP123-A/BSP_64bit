#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7504f0_types.h"

namespace game::h7504f0 {

namespace exe {
inline s32 LuaTrigger_FireCallback(Word self) { return callVia<s32>(k3_0074FDD0, game::exe::fn::script::BSP_LuaTrigger_FireCallback, self); }
inline u8 PlaneSquadron_AnyCanDropOrdnance(Word self, Word a1) { return callVia<u8>(k3_007ED790, game::exe::fn::planeSquadron::anyCanDropOrdnance, self, {a1}); }
}
}
