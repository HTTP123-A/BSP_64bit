#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7eb380_types.h"

namespace game::h7eb380 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<PlaneSoundSettings>& g_F8BBD8 = global<Ref<PlaneSoundSettings>>(game::exe::var::mission::sounds);
// values of our mod in the exe: the plane it watches, the time of its last word and a force
inline Ref<Plane>& g_modPlane = global<Ref<Plane>>(game::exe::var::ultra::ultra_1253088);
inline u32& g_modTime = global<u32>(game::exe::var::ultra::ultra_125308C);
inline float& g_modForce = global<float>(game::exe::var::ultra::ultra_125309C);
inline float& g_modLeastForce = global<float>(game::exe::var::ultra::ultra_1252150);
inline float& g_modAdded = global<float>(game::exe::var::ultra::ultra_125215C);
inline float& g_modLeast = global<float>(game::exe::var::ultra::ultra_1252160);
inline float& g_modFullStrength = global<float>(game::exe::var::ultra::ultra_1252168);
inline float& g_modBoost = global<float>(game::exe::var::ultra::ultra_125216C);
inline float& g_modMostForce = global<float>(game::exe::var::ultra::ultra_1252170);
inline float& g_modForceUnit = global<float>(game::exe::var::ultra::ultra_1252184);
constexpr u32 kText_rpm = game::exe::var::text::rpm;   // "rpm"
constexpr u32 kText_load = game::exe::var::text::load;   // "load"
constexpr u32 kText_Pass = game::exe::var::text::Pass;   // "Pass"
namespace exe {
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline GameTuning* GameTuning_GetSingleton() { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, 0); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 PlaneFxComponent_StopAllEffects(Word self) { return callVia<s32>(k3_007EB0E0, game::exe::fn::planes::BSP_PlaneFxComponent_StopAllEffects, self); }
inline s32 PlaneFxComponent_StartClassLoops(Word self) { return callVia<s32>(k3_007EB160, game::exe::fn::planes::startLoops, self); }
inline s32 EffectHolder_StopEffectC(Word self) { return callVia<s32>(k3_007E1B30, game::exe::fn::other::BSP_EffectHolder_StopEffectC_007e1b30, self); }
inline s32 EffectHolder_EnsureStarted(Word self, Word a1) { return callVia<s32>(k3_007EAE30, game::exe::fn::planes::startSound, self, {a1}); }
inline s32 PlaneEngineSound_StepParams(Word self, Word a1) { return callVia<s32>(k3_007DE490, game::exe::fn::planes::BSP_PlaneEngineSound_StepParams, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline u32 GetTickCount() { return call<u32>(imported(s32(game::exe::var::import::kernel32_GetTickCount)), 0); }
}
}
