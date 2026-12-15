#pragma once
#include "h778860_types.h"

namespace game::h778860 {

namespace exe {
inline s32 WeaponDirector_SlotPathObject(Word self, Word a1) { return call<s32>(0x71BFC0, self, {a1}); }
}
}
