#pragma once
#include "h864fd0_types.h"

namespace game::h864fd0 {

namespace exe {
inline u8 UnitGunneryVisibility_Test(Word self, Word a1) { return call<u8>(0x864D90, self, {a1}); }
}
}
