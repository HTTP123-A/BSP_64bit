#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7eb380_types.h"

namespace game::h7eb380 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<PlaneSoundSettings>& g_F8BBD8 = global<Ref<PlaneSoundSettings>>(0xF8BBD8);
// values of our mod in the exe: the plane it watches, the time of its last word and a force
inline Ref<Plane>& g_modPlane = global<Ref<Plane>>(0x1253088);
inline u32& g_modTime = global<u32>(0x125308C);
inline float& g_modForce = global<float>(0x125309C);
inline float& g_modLeastForce = global<float>(0x1252150);
inline float& g_modAdded = global<float>(0x125215C);
inline float& g_modLeast = global<float>(0x1252160);
inline float& g_modFullStrength = global<float>(0x1252168);
inline float& g_modBoost = global<float>(0x125216C);
inline float& g_modMostForce = global<float>(0x1252170);
inline float& g_modForceUnit = global<float>(0x1252184);
constexpr u32 kText_rpm = 0xD08688;   // "rpm"
constexpr u32 kText_load = 0xD08680;   // "load"
constexpr u32 kText_Pass = 0xD08678;   // "Pass"
namespace exe {
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(0x42AC60, self, {a1, a2}); }
inline GameTuning* GameTuning_GetSingleton() { return call<GameTuning*>(0x42E740, 0); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 PlaneFxComponent_StopAllEffects(Word self) { return call<s32>(0x7EB0E0, self); }
inline s32 PlaneFxComponent_StartClassLoops(Word self) { return callVia<s32>(k3_007EB160, 0x7EB160, self); }
inline s32 EffectHolder_StopEffectC(Word self) { return callVia<s32>(k3_007E1B30, 0x7E1B30, self); }
inline s32 EffectHolder_EnsureStarted(Word self, Word a1) { return call<s32>(0x7EAE30, self, {a1}); }
inline s32 PlaneEngineSound_StepParams(Word self, Word a1) { return callVia<s32>(k3_007DE490, 0x7DE490, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline u32 GetTickCount() { return call<u32>(imported(0xCE22AC), 0); }
}
}
