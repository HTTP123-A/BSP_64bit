#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7d0b80_types.h"

namespace game::h7d0b80 {
constexpr u32 kText_aileron_l = game::exe::var::text::aileron_l;   // "aileron_l"
constexpr u32 kText_aileron_r = game::exe::var::text::aileron_r;   // "aileron_r"
constexpr u32 kText_balszarny_letorik = game::exe::var::text::balszarny_letorik;   // "balszarny letorik"
constexpr u32 kText_jobbszarny_letorik = game::exe::var::text::jobbszarny_letorik;   // "jobbszarny letorik"
constexpr u32 kText_lwing = game::exe::var::text::lwing;   // "lwing"
constexpr u32 kText_rwing = game::exe::var::text::rwing;   // "rwing"
inline Ref<Session>& g_session = global<Ref<Session>>(game::exe::var::theGame);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline u32 Node_GetInverseWorldMatrix(Word self) { return callVia<u32>(k3_00B6E0D0, game::exe::fn::physics::matrixToPart, self); }
inline s32 Node_CollectDescendantsMatching(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6F9A0, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 RefCountedHandle_Release(Word self) { return callVia<s32>(k3_0041DE40, game::exe::fn::other::BSP_RefCountedHandle_Release, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Vector3f_DivideByScalarInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE80, game::exe::fn::other::BSP_Vector3f_DivideByScalarInPlace, self, {a1}); }
inline s32 Vector3f_AddInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AEB0, game::exe::fn::other::BSP_Vector3f_AddInPlace, self, {a1}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline s32 EffectHandle_Copy(Word self, Word a1) { return callVia<s32>(k3_00440490, game::exe::fn::shared::fn_440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return callVia<s32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline PlaneDebris* PlaneDebrisSpawner_Create(Word self, Word a1) { return callVia<PlaneDebris*>(k3_00498F80, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Create, self, {a1}); }
inline s32 PlaneDebris_Spawn(Word self) { return callVia<s32>(k3_0049A760, game::exe::fn::planes::BSP_PlaneDebris_Spawn, self); }
inline Ref<Node>* NodeList_At(Word self, Word a1) { return callVia<Ref<Node>*>(k3_004FB230, game::exe::fn::planes::fn_4FB230, self, {a1}); }
inline s32 NodeList_Destroy(Word self) { return callVia<s32>(k3_004FDC20, game::exe::fn::other::fn_4FDC20, self); }
inline Node* Model_FindNoteNode(Word self, Word a1) { return callVia<Node*>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 Node_CollectChildrenByNamePrefix(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071BA20, game::exe::fn::other::BSP_Node_CollectChildrenByNamePrefix, self, {a1, a2}); }
inline Vec3* Aabb_Center(Word self, Word a1) { return callVia<Vec3*>(k3_007B8F20, game::exe::fn::other::BSP_Aabb_Center, self, {a1}); }
inline s32 Plane_HideModel(Word self) { return callVia<s32>(k3_007BAC80, game::exe::fn::planes::hideModel, self); }
inline s32 Plane_BindCrashEffect(Word self) { return callVia<s32>(k3_007BC4E0, game::exe::fn::hit::planeHitsWater, self); }
inline s32 Plane_SpawnDebrisParts(Word self, Word a1, Word a2) { return callVia<s32>(k3_007CAAD0, game::exe::fn::planes::BSP_Plane_SpawnDebrisParts, self, {a1, a2}); }
inline s32 Plane_HideOtherMeshHolders(Word self) { return callVia<s32>(k3_007D0820, game::exe::fn::models::BSP_Plane_HideOtherMeshHolders, self); }
inline s32 PlaneEngineList_StopAll(Word self) { return callVia<s32>(k3_007DE600, game::exe::fn::planes::BSP_PlaneEngineList_StopAll, self); }
inline s32 PlaneEngineList_DestroyEngineAt(Word self, Word a1) { return callVia<s32>(k3_007EB0B0, game::exe::fn::planes::BSP_PlaneEngineList_DestroyEngineAt, self, {a1}); }
inline Ref<Effect>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Effect>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline Ref<Effect>* PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Effect>*>(k3_008689C0, game::exe::fn::planes::effectOnPart, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
