// xweapons6e1060y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e1060y_types.h"

namespace game::xweapons6e1060y {
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline float* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<float*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Object_3* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_3*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<s32>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline Object_3* PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<Object_3*>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline Object_3* PointEffect_SetWorldMatrix(Word self, Word a1) { return callVia<Object_3*>(k3_0053D9C0, game::exe::fn::shot::splash, self, {a1}); }
inline s32 Observer_NotifySlot0C(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00696350, game::exe::fn::entity::runsOut, self, edx_, {a1}); }
inline Object_3* BombProjectile_TrailLastPoint(Word self, Word a1) { return callVia<Object_3*>(k3_006E0CD0, game::exe::fn::weapons::BSP_BombProjectile_TrailLastPoint, self, {a1}); }
inline s32 ProjectileShot_AdvanceOwnerGrace(Word self, Word a1) { return callVia<s32>(k3_006E6900, game::exe::fn::shot::spareOwner, self, {a1}); }
inline s32 Effect_SpawnOrientedPointEffect(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0084B6F0, game::exe::fn::shot::endEffect, self, edx_, {a1}); }
inline s32 Projectile_SweepStepSegment(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callRegistersVia<s32>(k3_0084C430, game::exe::fn::hit::testHit, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline Object_3* Matrix_OrthonormalizeBasisRows(Word self) { return callVia<Object_3*>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
