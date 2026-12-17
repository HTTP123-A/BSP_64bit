// xocean6e2570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean6e2570e_types.h"

namespace game::xocean6e2570e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_WaterMineClass = game::exe::var::rdata::rdata_CFA59C;   // table of functions
constexpr u32 kText_MWaterMine = game::exe::var::text::MWaterMine;   // "MWaterMine"
constexpr u32 kText_powerlost = game::exe::var::text::powerlost;   // "powerlost"
constexpr u32 kText_v = game::exe::var::planes::stateMessage;   // " )v"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float OceanWaveField_CoverageMask(Word self, Word a1, Word a2) { return callFloatVia(k3_00B9CF50, game::exe::fn::ocean::BSP_OceanWaveField_CoverageMask, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Object_8* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_8*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline u8 UnitInstance_IsAliveAndVisible(Word self) { return callVia<u8>(k3_0043F080, game::exe::fn::entity::isAliveAndVisible, self); }
inline Object_8* PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<Object_8*>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 BulletClass_Construct(Word self) { return callVia<s32>(k3_006E8320, game::exe::fn::shotClass::makeBullet, self); }
inline s32 BombClass_DestructBody(Word self) { return callVia<s32>(k3_006EA2C0, game::exe::fn::weapons::BSP_BombClass_DestructBody, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline float OceanWaveField_SampleHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078C890, game::exe::fn::ocean::BSP_OceanWaveField_SampleHeight, self, {a1, a2}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<Vec3*>(k3_0078D1B0, game::exe::fn::sea::meetWave, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline u8 Plane_IsDownOrHumanHeld(Word self) { return callVia<u8>(k3_007BC5B0, game::exe::fn::planes::isDown, self); }
inline bool Plane_SetFlightState(Word self, Word a1) { return callVia<bool>(k3_007C1430, game::exe::fn::planes::setState, self, {a1}); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloatVia(k3_007D99C0, game::exe::fn::planes::forwardSpeed, self); }
inline Object_8* Explosion_ApplyRadialDamage(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_8*>(k3_0084BAD0, game::exe::fn::shot::burstDamage, self, edx_, {a1, a2, a3, a4}); }
inline u8 PointEffect_IsFinished(Word self) { return callVia<u8>(k3_00865FE0, game::exe::fn::other::BSP_PointEffect_IsFinished, self); }
inline s32 EffectHandle_RequestStop(Word self) { return callVia<s32>(k3_00866B70, game::exe::fn::effect::stop, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Object_8* MissionScoring_PlaneAchievement(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_0090F6C0, game::exe::fn::planes::achievement, self, {a1, a2}); }
inline Object_8* MissionEntity_Kill(Word self, Word a1) { return callVia<Object_8*>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
