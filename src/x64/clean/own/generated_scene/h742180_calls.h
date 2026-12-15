#pragma once
#include "h742180_types.h"

namespace game::h742180 {

namespace exe {
inline s32 MissionEntity_OnKilledPlayerUnit(Word self) { return call<s32>(0x779AF0, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return call<s32>(0x926D90, self, {a1}); }
}
}
