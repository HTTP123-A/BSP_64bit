#pragma once
#include "h9fbb20_types.h"

namespace game::h9fbb20 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return call<GameTuning*>(0x42E740, self); }
inline s32 Circle2D_TangentPointsFrom(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x4F4840, self, edx_, {a1, a2, a3}); }
}
}
