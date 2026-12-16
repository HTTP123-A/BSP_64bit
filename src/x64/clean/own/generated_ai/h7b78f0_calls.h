#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7b78f0_types.h"

namespace game::h7b78f0 {

namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return call<GameTuning*>(0x42E740, self); }
inline bool PilotControl_AltLoadoutActive(Word self) { return callVia<bool>(k3_007B58D0, 0x7B58D0, self); }
inline s32 Unit_FindAimRocket(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C1EB0, 0x7C1EB0, self, {a1, a2}); }
}
}
