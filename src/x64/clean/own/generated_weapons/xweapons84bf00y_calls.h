// xweapons84bf00y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons84bf00y_types.h"

namespace game::xweapons84bf00y {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
inline s32& g_F8769C = global<s32>(game::exe::var::data::data_F8769C);
namespace exe {
inline bool SpatialIndex_SweepSegments(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0098B370, game::exe::fn::hit::meetsObject, self, {a1, a2, a3}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 RegisteredType4Tracer_SetReciprocal(Word self, Word a1) { return callVia<s32>(k3_00BA9900, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetReciprocal, self, {a1}); }
inline s32 RegisteredType4Tracer_SetTextureRate(Word self, Word a1) { return callVia<s32>(k3_00BA9920, game::exe::fn::render::BSP_RegisteredType4Tracer_SetTextureRate, self, {a1}); }
inline s32 RegisteredType4Tracer_SetAlphaScale(Word self, Word a1) { return callVia<s32>(k3_00BA9940, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetAlphaScale, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthScale(Word self, Word a1) { return callVia<s32>(k3_00BA99C0, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthScale, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthScaler(Word self, Word a1) { return callVia<s32>(k3_00BA99E0, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthScaler, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthOffset(Word self, Word a1) { return callVia<s32>(k3_00BA9A00, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthOffset, self, {a1}); }
inline s32 RegisteredType4Tracer_SetBoneLength(Word self, Word a1) { return callVia<s32>(k3_00BA9A20, game::exe::fn::models::BSP_RegisteredType4Tracer_SetBoneLength, self, {a1}); }
inline s32 RegisteredType4Tracer_SetHeightScale(Word self, Word a1) { return callVia<s32>(k3_00BA9A40, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetHeightScale, self, {a1}); }
inline s32 RegisteredType4Tracer_SetLocalSpace(Word self, Word a1) { return callVia<s32>(k3_00BA9A60, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetLocalSpace, self, {a1}); }
inline s32 RegisteredType4Tracer_SetFadeIn(Word self, Word a1) { return callVia<s32>(k3_00BA9A70, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetFadeIn, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthEndpoints(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BA9A90, game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthEndpoints, self, {a1, a2}); }
inline bool SkinedWaterTracer_IsComplete(Word self) { return callVia<bool>(k3_00BAA510, game::exe::fn::models::BSP_SkinedWaterTracer_IsComplete, self); }
inline s32 SkinedWaterTracer_Update(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BAABB0, game::exe::fn::models::BSP_SkinedWaterTracer_Update, self, {a1, a2, a3, a4, a5, a6}); }
inline Node* NativeTracerPool_AllocateStaticRawSlot() { return callVia<Node*>(k3_00BAC660, game::exe::fn::effects::BSP_NativeTracerPool_AllocateStaticRawSlot, 0); }
inline RegisteredType4Tracer* NativeTracer_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<RegisteredType4Tracer*>(k3_00BAD6F0, game::exe::fn::effects::BSP_NativeTracer_Construct, self, {a1, a2, a3, a4, a5}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 ProjectileTrace_HitLandingTroops(Word self, Word a1) { return callVia<s32>(k3_00428420, game::exe::fn::hit::widen, self, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline s32 HitRecord_SetShot(Word self, Word a1) { return callVia<s32>(k3_00470350, game::exe::fn::hit::setShot, self, {a1}); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline s32 Plane_BindCrashEffect(Word self) { return callVia<s32>(k3_007BC4E0, game::exe::fn::hit::planeHitsWater, self); }
inline s32 Projectile_NotifyEntityHitChain(Word self, Word a1) { return callVia<s32>(k3_0084AFD0, game::exe::fn::hit::tellHit, self, {a1}); }
inline Object_10* Projectile_TraceWaterSurfaceEntry(Word self, Word edx_) { return callRegistersVia<Object_10*>(k3_0084B380, game::exe::fn::hit::meetSea, self, edx_); }
inline Object_10* Projectile_TraceWaterSurfaceExit(Word self, Word edx_) { return callRegistersVia<Object_10*>(k3_0084B4B0, game::exe::fn::hit::meetSeaFloor, self, edx_); }
inline s32 Projectile_OnImpact(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0084BC60, game::exe::fn::hit::shotHits, 0, edx_, {a1, a2, a3, a4}); }
}
}
