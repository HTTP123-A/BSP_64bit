#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "landing_lane_update_formation_types.h"

namespace game::ai_landing_lane_update_formation {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
inline const Vec3& g_worldUp = global<Vec3>(game::exe::var::data::data_F8758C);
namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 WeightedIndex_PickBySeed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00480A90, game::exe::fn::other::BSP_WeightedIndex_PickBySeed, self, edx_); }
inline SoldierNode* SoldierList_NewNode(Word a1, Word a2, Word a3) { return callVia<SoldierNode*>(k3_00485920, game::exe::fn::scene::fn_485920, 0, {a1, a2, a3}); }
inline s32 SoldierList_AddToCount(Word self, Word a1) { return callVia<s32>(k3_0048FFB0, game::exe::fn::other::fn_48FFB0, self, {a1}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B0F80, game::exe::fn::soldier::plays, self, {a1, a2, a3}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return callVia<bool>(k3_004B48E0, game::exe::fn::scene::gameSees, self, {a1}); }
inline PathEntity* PathObject_GetEntity(Word self) { return callVia<PathEntity*>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline s32 CameraPath_SampleWorld_7B03C0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B03C0, game::exe::fn::camera::BSP_CameraPath_SampleWorld, self, {a1, a2, a3, a4}); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B04C0, game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, self, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0087FA20, game::exe::fn::ocean::BSP_Landscape_ForwardLocalHeight, self, {a1, a2}); }
inline Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_0087FB90, game::exe::fn::ocean::BSP_Landscape_ForwardLocalNormal, self, {a1, a2, a3}); }
}
}
