#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9aac70_types.h"

namespace game::h9aac70 {

namespace exe {
inline s32 BotTaskDogfight_SelectTarget(Word self) { return callVia<s32>(k3_009AA630, 0x9AA630, self); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_8* GameTuning_GetSingleton(Word self) { return call<Object_8*>(0x42E740, self); }
inline float Unit_MinKind21ComponentSpeed(Word self) { return callFloat(0x7C2610, self); }
}
}
