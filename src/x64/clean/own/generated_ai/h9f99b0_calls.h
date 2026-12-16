#pragma once
#include "h9f99b0_types.h"

namespace game::h9f99b0 {

namespace exe {
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return call<bool>(game::exe::fn::planes::turnsWell, self); }
}
}
