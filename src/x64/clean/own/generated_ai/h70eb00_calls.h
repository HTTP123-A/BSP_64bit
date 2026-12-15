#pragma once
#include "h70eb00_types.h"

namespace game::h70eb00 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return call<s32>(0x42B260, self); }
inline s32 Unit_WakePointAtDistance(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x811150, self, {a1, a2, a3, a4}); }
}
}
