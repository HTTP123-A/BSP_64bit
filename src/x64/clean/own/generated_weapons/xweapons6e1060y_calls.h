// xweapons6e1060y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e1060y_types.h"

namespace game::xweapons6e1060y {
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline float* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<float*>(0x4142E0, self, {a1, a2}); }
inline Object_3* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_3*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetWorldPositionRefreshed(Word self) { return call<s32>(0x427EB0, self); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline Object_3* PointEffect_SetWorldPoint(Word self, Word a1) { return call<Object_3*>(0x4842C0, self, {a1}); }
inline Object_3* PointEffect_SetWorldMatrix(Word self, Word a1) { return call<Object_3*>(0x53D9C0, self, {a1}); }
inline s32 Observer_NotifySlot0C(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00696350, 0x696350, self, edx_, {a1}); }
inline Object_3* BombProjectile_TrailLastPoint(Word self, Word a1) { return callVia<Object_3*>(k3_006E0CD0, 0x6E0CD0, self, {a1}); }
inline s32 ProjectileShot_AdvanceOwnerGrace(Word self, Word a1) { return callVia<s32>(k3_006E6900, 0x6E6900, self, {a1}); }
inline s32 Effect_SpawnOrientedPointEffect(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x84B6F0, self, edx_, {a1}); }
inline s32 Projectile_SweepStepSegment(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callRegisters<s32>(0x84C430, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline Object_3* Matrix_OrthonormalizeBasisRows(Word self) { return call<Object_3*>(0x85DC80, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
