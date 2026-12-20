#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "landing_troop_tick_fake_effects_types.h"

namespace game::effects_landing_troop_tick_fake_effects {
inline Ref<Object_16>& g_E188A8 = owners::game<Ref<Object_16>>();
namespace exe {
inline float Camera_GetFovAspectProduct(Word self) { return callFloatVia(k3_00B6FC30, game::exe::fn::scene::cameraAngle, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline Object_20* SoldierGlobals_GetSingleton(Word self) { return callVia<Object_20*>(k3_00485520, game::exe::fn::scene::soldierSettings, self); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B0F80, game::exe::fn::soldier::plays, self, {a1, a2, a3}); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
}
}
