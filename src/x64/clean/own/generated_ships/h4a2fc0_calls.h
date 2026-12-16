#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4a2fc0_types.h"

namespace game::h4a2fc0 {
inline u8& g_troopsOn = global<u8>(0xE081C0);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Vec3& g_worldUp = global<Vec3>(0xF8758C);
namespace exe {
inline const Vec4* Vector4f_Transform(Word self, Word a1, Word a2) { return call<const Vec4*>(0xB62D10, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline bool SoldierEntity_UpdateClipVisibility(Word self, Word a1) { return callVia<bool>(k3_0048A010, 0x48A010, self, {a1}); }
inline s32 LandingTroop_TickFakeEffects(Word self, Word a1) { return callVia<s32>(k3_0048A6D0, 0x48A6D0, self, {a1}); }
inline s32 LandingTroop_SpawnMissingMemberEntities(Word self) { return call<s32>(0x48AF00, self); }
inline s32 LandingTroop_TickMembers(Word self, Word a1) { return call<s32>(0x48B120, self, {a1}); }
inline s32 LandingTroopManager_RemoveShip(Word self, Word a1, Word a2) { return callVia<s32>(k3_00491E70, 0x491E70, self, {a1, a2}); }
inline s32 LandingTroop_DisembarkSoldiers(Word self) { return call<s32>(0x4A0D20, self); }
inline bool Game_IsAabbInView(Word self, Word a1) { return call<bool>(0x4B48E0, self, {a1}); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B03C0, 0x7B03C0, self, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0087FA20, 0x87FA20, self, {a1, a2}); }
inline const Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_0087FB90, 0x87FB90, self, {a1, a2, a3}); }
}
}
