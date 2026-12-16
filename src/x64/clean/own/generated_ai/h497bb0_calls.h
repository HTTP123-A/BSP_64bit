#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h497bb0_types.h"

namespace game::h497bb0 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline const Vec3& g_worldUp = global<Vec3>(0xF8758C);
namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 WeightedIndex_PickBySeed(Word self, Word edx_) { return callRegisters<s32>(0x480A90, self, edx_); }
inline SoldierNode* SoldierList_NewNode(Word a1, Word a2, Word a3) { return call<SoldierNode*>(0x485920, 0, {a1, a2, a3}); }
inline s32 SoldierList_AddToCount(Word self, Word a1) { return call<s32>(0x48FFB0, self, {a1}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4B0F80, self, {a1, a2, a3}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return call<bool>(0x4B48E0, self, {a1}); }
inline PathEntity* PathObject_GetEntity(Word self) { return call<PathEntity*>(0x7ACA30, self); }
inline s32 CameraPath_SampleWorld_7B03C0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B03C0, 0x7B03C0, self, {a1, a2, a3, a4}); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x7B04C0, self, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0087FA20, 0x87FA20, self, {a1, a2}); }
inline Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_0087FB90, 0x87FB90, self, {a1, a2, a3}); }
}
}
