// xocean85eb20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean85eb20e_types.h"

namespace game::xocean85eb20e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Object_6* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_6*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_23* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_23*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline bool BombProjectile_HandleMessage(Word self, Word a1) { return callVia<bool>(k3_006E09F0, game::exe::fn::weapons::BSP_BombProjectile_HandleMessage, self, {a1}); }
inline s32 BombProjectile_PlaceStepPose(Word self, Word a1) { return callVia<s32>(k3_006E1060, game::exe::fn::weapons::BSP_BombProjectile_PlaceStepPose, self, {a1}); }
inline s32 MDestroyer_ReleaseSubObjects(Word self) { return callVia<s32>(k3_006E1860, game::exe::fn::other::BSP_MDestroyer_ReleaseSubObjects, self); }
inline s32 BombFamily_DetachFromWorldLists(Word self) { return callVia<s32>(k3_006E29C0, game::exe::fn::ordnance::leaves, self); }
inline s32 BombProjectile_Activate(Word self) { return callVia<s32>(k3_006E2E10, game::exe::fn::bomb::activate, self); }
inline s32 ProjectileShot_SetWaterMode(Word self, Word a1) { return callVia<s32>(k3_006E6450, game::exe::fn::ocean::BSP_ProjectileShot_SetWaterMode, self, {a1}); }
inline Object_15* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_007135C0, game::exe::fn::ship::makeModel, self, {a1, a2}); }
inline s32 SessionMessage_WATERMINE_ARM_Construct(Word self) { return callVia<s32>(k3_007648B0, game::exe::fn::ocean::BSP_SessionMessage_WATERMINE_ARM_Construct, self); }
inline Object_6* Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<Object_6*>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline s32 WaterMine_Arm(Word self) { return callVia<s32>(k3_0085F1E0, game::exe::fn::ocean::BSP_WaterMine_Arm, self); }
inline Ref<Object_28>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_28>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline Object_6* MissionEntity_Kill(Word self, Word a1) { return callVia<Object_6*>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
}
}
