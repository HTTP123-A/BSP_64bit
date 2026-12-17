// xscene7f84e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7f84e0_types.h"

namespace game::xscene7f84e0 {
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kTable_RocketProjectile = game::exe::var::rdata::rdata_D090CC;   // table of functions
constexpr u32 kTable_RocketProjectile_ = game::exe::var::rdata::rdata_D090C4;   // table of functions
constexpr u32 kTable_RocketProjectile__ = game::exe::var::rdata::rdata_D090C0;   // table of functions
constexpr u32 kTable_RocketProjectile___ = game::exe::var::rdata::rdata_D090B8;   // table of functions
constexpr u32 kTable_RocketProjectile____ = game::exe::var::rdata::rdata_D09078;   // table of functions
constexpr u32 kTable_RocketProjectile_____ = game::exe::var::rdata::rdata_D09060;   // table of functions
constexpr u32 kText_Rocket = game::exe::var::text::Rocket;   // "Rocket"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
inline u8& g_F874FD = global<u8>(game::exe::var::anyHoming);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline RocketProjectile* operator_new(Word a1) { return call<RocketProjectile*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline Object_15* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_15*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline s32 Vector3f_DivideByScalarInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE80, game::exe::fn::other::BSP_Vector3f_DivideByScalarInPlace, self, {a1}); }
inline Vec3* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline s32 Matrix_SetForwardOrthonormalize(Word self, Word a1) { return callVia<s32>(k3_0042D5E0, game::exe::fn::other::BSP_Matrix_SetForwardOrthonormalize, self, {a1}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 ProfileCheckpointRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00437490, game::exe::fn::other::BSP_ProfileCheckpointRecord_CopyConstruct, self, {a1}); }
inline Object_15* HitRecord_SetShot(Word self, Word a1) { return callVia<Object_15*>(k3_00470350, game::exe::fn::hit::setShot, self, {a1}); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline s32 PointEffect_SetWorldPoint(Word self, Word a1) { return callVia<s32>(k3_004842C0, game::exe::fn::shot::touchWater, self, {a1}); }
inline s32 function_61D6A0(Word self) { return callVia<s32>(k3_0061D6A0, game::exe::fn::save::fn_61D6A0, self); }
inline s32 ProfileBonusRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F4A0, game::exe::fn::other::BSP_ProfileBonusRecord_Assign, self, {a1}); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, game::exe::fn::other::BSP_ProfileBonusRecord_DestroyStrings, self); }
inline s32 STL_DestroyRange_ProfileBonusRecord(Word a1, Word a2) { return callVia<s32>(k3_006257A0, game::exe::fn::other::STL_DestroyRange_ProfileBonusRecord_006257A0, 0, {a1, a2}); }
inline s32 ProjectileShot_IgniteMotor(Word self) { return callVia<s32>(k3_006E1CD0, game::exe::fn::other::BSP_ProjectileShot_IgniteMotor, self); }
inline s32 BombProjectile_Construct(Word self, Word a1) { return callVia<s32>(k3_006E2670, game::exe::fn::weapons::BSP_BombProjectile_Construct, self, {a1}); }
inline s32 Entity_SetWorldPositionDirect(Word self, Word a1) { return callVia<s32>(k3_006E8040, game::exe::fn::other::BSP_Entity_SetWorldPositionDirect, self, {a1}); }
inline s32 function_7F7A50(Word self) { return callVia<s32>(k3_007F7A50, game::exe::fn::save::fn_7F7A50, self); }
inline s32 STL_Tree_LowerBound(Word self, Word a1) { return callVia<s32>(k3_007F8400, game::exe::fn::other::STL_Tree_LowerBound_007f8400, self, {a1}); }
inline s32 STL_Tree_UpperBound(Word self, Word a1) { return callVia<s32>(k3_007F84E0, game::exe::fn::other::STL_Tree_UpperBound_007f84e0, self, {a1}); }
inline s32 function_7F8650(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007F8650, game::exe::fn::scene::fn_7F8650, 0, {a1, a2, a3, a4, a5}); }
inline s32 ProfileBonusRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_007F9020, game::exe::fn::other::BSP_ProfileBonusRecord_CopyConstruct, self, {a1}); }
inline s32 STL_ProfileBonusRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007F9FF0, game::exe::fn::other::STL_ProfileBonusRange_Fill_007f9ff0, 0, {a1, a2, a3}); }
inline s32 function_7FA090(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007FA090, game::exe::fn::other::fn_7FA090, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_7FA450() { return callVia<s32>(k3_007FA450, game::exe::fn::save::fn_7FA450, 0); }
inline s32 function_7FA560(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007FA560, game::exe::fn::other::fn_7FA560, 0, {a1, a2, a3}); }
inline s32 STL_ProfileBonusRange_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007FA590, game::exe::fn::app::STL_ProfileBonusRange_UninitFillN_007fa590, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_ProfileTransientTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007FB230, game::exe::fn::other::STL_ProfileTransientTree_EraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ProfileBonusRange_UninitFillNTag(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007FB390, game::exe::fn::app::STL_ProfileBonusRange_UninitFillNTag_007fb390, self, {a1, a2, a3}); }
inline s32 function_7FBDA0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007FBDA0, game::exe::fn::other::fn_7FBDA0, self, {a1, a2, a3}); }
inline s32 ReconList_Clear(Word self) { return callVia<s32>(k3_008042B0, game::exe::fn::other::BSP_ReconList_Clear, self); }
inline Object_30* Recon_EnsureSlot(Word self) { return callVia<Object_30*>(k3_008053C0, game::exe::fn::entity::knowledgeOf, self); }
inline float Rocket_FlightTimeToRange(Word self, Word a1) { return callFloatVia(k3_00809E10, game::exe::fn::render::BSP_Rocket_FlightTimeToRange, self, {a1}); }
inline RocketProjectile* RocketProjectile_Construct(Word self, Word a1) { return callVia<RocketProjectile*>(k3_0080AB40, game::exe::fn::weapons::BSP_RocketProjectile_Construct, self, {a1}); }
inline Object_15* Projectile_OnImpact(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_15*>(k3_0084BC60, game::exe::fn::hit::shotHits, 0, edx_, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 EffectHandle_RequestStop(Word self) { return callVia<s32>(k3_00866B70, game::exe::fn::effect::stop, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
