#pragma once
#include "h43f7f0_types.h"

namespace game::h43f7f0 {

namespace exe {
inline bool UnitInstance_ApplyHitRecord(Word self, Word a1) { return call<bool>(0x8777D0, self, {a1}); }
}
}
