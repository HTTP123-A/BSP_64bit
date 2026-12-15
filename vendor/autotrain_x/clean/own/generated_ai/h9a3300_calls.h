#pragma once
#include "h9a3300_types.h"

namespace game::h9a3300 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloat(0x7BCC80, self, {a1}); }
}
}
