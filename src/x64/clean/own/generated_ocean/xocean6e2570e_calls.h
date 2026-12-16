// xocean6e2570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean6e2570e_types.h"

namespace game::xocean6e2570e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_WaterMineClass = 0xCFA59C;   // table of functions
constexpr u32 kText_MWaterMine = 0xCFA5C0;   // "MWaterMine"
constexpr u32 kText_powerlost = 0xD059F8;   // "powerlost"
constexpr u32 kText_v = 0xD03504;   // " )v"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float OceanWaveField_CoverageMask(Word self, Word a1, Word a2) { return callFloat(0xB9CF50, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline Object_8* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_8*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline u8 UnitInstance_IsAliveAndVisible(Word self) { return callVia<u8>(k3_0043F080, 0x43F080, self); }
inline Object_8* PointEffect_SetWorldPoint(Word self, Word a1) { return call<Object_8*>(0x4842C0, self, {a1}); }
inline s32 BulletClass_Construct(Word self) { return call<s32>(0x6E8320, self); }
inline s32 BombClass_DestructBody(Word self) { return callVia<s32>(k3_006EA2C0, 0x6EA2C0, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline float OceanWaveField_SampleHeight(Word self, Word a1, Word a2) { return callFloat(0x78C890, self, {a1, a2}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_0078D1B0, 0x78D1B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline u8 Plane_IsDownOrHumanHeld(Word self) { return callVia<u8>(k3_007BC5B0, 0x7BC5B0, self); }
inline bool Plane_SetFlightState(Word self, Word a1) { return call<bool>(0x7C1430, self, {a1}); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloatVia(k3_007D99C0, 0x7D99C0, self); }
inline Object_8* Explosion_ApplyRadialDamage(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_8*>(k3_0084BAD0, 0x84BAD0, self, edx_, {a1, a2, a3, a4}); }
inline u8 PointEffect_IsFinished(Word self) { return call<u8>(0x865FE0, self); }
inline s32 EffectHandle_RequestStop(Word self) { return call<s32>(0x866B70, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Object_8* MissionScoring_PlaneAchievement(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_0090F6C0, 0x90F6C0, self, {a1, a2}); }
inline Object_8* MissionEntity_Kill(Word self, Word a1) { return callVia<Object_8*>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
