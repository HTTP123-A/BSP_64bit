#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "pilot_bot_opportunistic_rocket_range_slot_types.h"

namespace game::ai_pilot_bot_opportunistic_rocket_range_slot {

namespace exe {
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return callVia<bool>(k3_0047B880, game::exe::fn::planes::turnsWell, self); }
}
}
