#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7ab590_types.h"

namespace game::h7ab590 {
inline Vec3& g_F8758C = global<Vec3>(game::exe::var::data::data_F8758C);
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline bool SoldierEntity_UpdateClipVisibility(Word self, Word a1) { return callVia<bool>(k3_0048A010, game::exe::fn::other::BSP_SoldierEntity_UpdateClipVisibility, self, {a1}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B0F80, game::exe::fn::soldier::plays, self, {a1, a2, a3}); }
inline s32 CommandBuilding_AddGarrisonParatrooper(Word self, Word a1) { return callVia<s32>(k3_006F39B0, game::exe::fn::other::BSP_CommandBuilding_AddGarrisonParatrooper, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
}
}
