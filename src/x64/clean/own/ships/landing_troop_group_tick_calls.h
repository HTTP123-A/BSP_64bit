#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "landing_troop_group_tick_types.h"

namespace game::ships_landing_troop_group_tick {
inline u8& g_troopsOn = global<u8>(game::exe::var::data::data_E081C0);
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
inline Vec3& g_worldUp = global<Vec3>(game::exe::var::data::data_F8758C);
namespace exe {
inline const Vec4* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<const Vec4*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline bool SoldierEntity_UpdateClipVisibility(Word self, Word a1) { return callVia<bool>(k3_0048A010, game::exe::fn::other::BSP_SoldierEntity_UpdateClipVisibility, self, {a1}); }
inline s32 LandingTroop_TickFakeEffects(Word self, Word a1) { return callVia<s32>(k3_0048A6D0, game::exe::fn::planes::BSP_LandingTroop_TickFakeEffects, self, {a1}); }
inline s32 LandingTroop_SpawnMissingMemberEntities(Word self) { return callVia<s32>(k3_0048AF00, game::exe::fn::planes::BSP_LandingTroop_SpawnMissingMemberEntities, self); }
inline s32 LandingTroop_TickMembers(Word self, Word a1) { return callVia<s32>(k3_0048B120, game::exe::fn::planes::BSP_LandingTroop_TickMembers, self, {a1}); }
inline s32 LandingTroopManager_RemoveShip(Word self, Word a1, Word a2) { return callVia<s32>(k3_00491E70, game::exe::fn::planes::BSP_LandingTroopManager_RemoveShip, self, {a1, a2}); }
inline s32 LandingTroop_DisembarkSoldiers(Word self) { return callVia<s32>(k3_004A0D20, game::exe::fn::planes::BSP_LandingTroop_DisembarkSoldiers, self); }
inline bool Game_IsAabbInView(Word self, Word a1) { return callVia<bool>(k3_004B48E0, game::exe::fn::scene::gameSees, self, {a1}); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B03C0, game::exe::fn::camera::BSP_CameraPath_SampleWorld, self, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0087FA20, game::exe::fn::ocean::BSP_Landscape_ForwardLocalHeight, self, {a1, a2}); }
inline const Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_0087FB90, game::exe::fn::ocean::BSP_Landscape_ForwardLocalNormal, self, {a1, a2, a3}); }
}
}
