#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h742180_types.h"

namespace game::h742180 {

namespace exe {
inline s32 MissionEntity_OnKilledPlayerUnit(Word self) { return call<s32>(0x779AF0, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
