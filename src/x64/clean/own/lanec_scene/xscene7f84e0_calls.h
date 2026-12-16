// xscene7f84e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7f84e0_types.h"

namespace game::xscene7f84e0 {
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kTable_RocketProjectile = 0xD090CC;   // table of functions
constexpr u32 kTable_RocketProjectile_ = 0xD090C4;   // table of functions
constexpr u32 kTable_RocketProjectile__ = 0xD090C0;   // table of functions
constexpr u32 kTable_RocketProjectile___ = 0xD090B8;   // table of functions
constexpr u32 kTable_RocketProjectile____ = 0xD09078;   // table of functions
constexpr u32 kTable_RocketProjectile_____ = 0xD09060;   // table of functions
constexpr u32 kText_Rocket = 0xCFA6B4;   // "Rocket"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
inline u8& g_F874FD = global<u8>(0xF874FD);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline RocketProjectile* operator_new(Word a1) { return call<RocketProjectile*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline Object_15* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_15*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline s32 Vector3f_DivideByScalarInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE80, 0x42AE80, self, {a1}); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline s32 Matrix_SetForwardOrthonormalize(Word self, Word a1) { return call<s32>(0x42D5E0, self, {a1}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 ProfileCheckpointRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00437490, 0x437490, self, {a1}); }
inline Object_15* HitRecord_SetShot(Word self, Word a1) { return call<Object_15*>(0x470350, self, {a1}); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return call<s32>(0x4842C0, self, {a1}); }
inline s32 function_61D6A0(Word self) { return call<s32>(0x61D6A0, self); }
inline s32 ProfileBonusRecord_Assign(Word self, Word a1) { return call<s32>(0x61F4A0, self, {a1}); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, 0x61F630, self); }
inline s32 STL_DestroyRange_ProfileBonusRecord(Word a1, Word a2) { return call<s32>(0x6257A0, 0, {a1, a2}); }
inline s32 ProjectileShot_IgniteMotor(Word self) { return callVia<s32>(k3_006E1CD0, 0x6E1CD0, self); }
inline s32 BombProjectile_Construct(Word self, Word a1) { return call<s32>(0x6E2670, self, {a1}); }
inline s32 Entity_SetWorldPositionDirect(Word self, Word a1) { return callVia<s32>(k3_006E8040, 0x6E8040, self, {a1}); }
inline s32 function_7F7A50(Word self) { return call<s32>(0x7F7A50, self); }
inline s32 STL_Tree_LowerBound(Word self, Word a1) { return call<s32>(0x7F8400, self, {a1}); }
inline s32 STL_Tree_UpperBound(Word self, Word a1) { return call<s32>(0x7F84E0, self, {a1}); }
inline s32 function_7F8650(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007F8650, 0x7F8650, 0, {a1, a2, a3, a4, a5}); }
inline s32 ProfileBonusRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_007F9020, 0x7F9020, self, {a1}); }
inline s32 STL_ProfileBonusRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x7F9FF0, 0, {a1, a2, a3}); }
inline s32 function_7FA090(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7FA090, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_7FA450() { return callVia<s32>(k3_007FA450, 0x7FA450, 0); }
inline s32 function_7FA560(Word a1, Word a2, Word a3) { return call<s32>(0x7FA560, 0, {a1, a2, a3}); }
inline s32 STL_ProfileBonusRange_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7FA590, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_ProfileTransientTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x7FB230, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ProfileBonusRange_UninitFillNTag(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x7FB390, self, {a1, a2, a3}); }
inline s32 function_7FBDA0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x7FBDA0, self, {a1, a2, a3}); }
inline s32 ReconList_Clear(Word self) { return call<s32>(0x8042B0, self); }
inline Object_30* Recon_EnsureSlot(Word self) { return call<Object_30*>(0x8053C0, self); }
inline float Rocket_FlightTimeToRange(Word self, Word a1) { return callFloatVia(k3_00809E10, 0x809E10, self, {a1}); }
inline RocketProjectile* RocketProjectile_Construct(Word self, Word a1) { return call<RocketProjectile*>(0x80AB40, self, {a1}); }
inline Object_15* Projectile_OnImpact(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_15*>(k3_0084BC60, 0x84BC60, 0, edx_, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 EffectHandle_RequestStop(Word self) { return call<s32>(0x866B70, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
