// xweapons84bf00y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons84bf00y_types.h"

namespace game::xweapons84bf00y {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
inline s32& g_F8769C = global<s32>(0xF8769C);
namespace exe {
inline bool SpatialIndex_SweepSegments(Word self, Word a1, Word a2, Word a3) { return call<bool>(0x98B370, self, {a1, a2, a3}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 RegisteredType4Tracer_SetReciprocal(Word self, Word a1) { return callVia<s32>(k3_00BA9900, 0xBA9900, self, {a1}); }
inline s32 RegisteredType4Tracer_SetTextureRate(Word self, Word a1) { return callVia<s32>(k3_00BA9920, 0xBA9920, self, {a1}); }
inline s32 RegisteredType4Tracer_SetAlphaScale(Word self, Word a1) { return callVia<s32>(k3_00BA9940, 0xBA9940, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthScale(Word self, Word a1) { return callVia<s32>(k3_00BA99C0, 0xBA99C0, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthScaler(Word self, Word a1) { return callVia<s32>(k3_00BA99E0, 0xBA99E0, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthOffset(Word self, Word a1) { return callVia<s32>(k3_00BA9A00, 0xBA9A00, self, {a1}); }
inline s32 RegisteredType4Tracer_SetBoneLength(Word self, Word a1) { return callVia<s32>(k3_00BA9A20, 0xBA9A20, self, {a1}); }
inline s32 RegisteredType4Tracer_SetHeightScale(Word self, Word a1) { return callVia<s32>(k3_00BA9A40, 0xBA9A40, self, {a1}); }
inline s32 RegisteredType4Tracer_SetLocalSpace(Word self, Word a1) { return callVia<s32>(k3_00BA9A60, 0xBA9A60, self, {a1}); }
inline s32 RegisteredType4Tracer_SetFadeIn(Word self, Word a1) { return callVia<s32>(k3_00BA9A70, 0xBA9A70, self, {a1}); }
inline s32 RegisteredType4Tracer_SetWidthEndpoints(Word self, Word a1, Word a2) { return call<s32>(0xBA9A90, self, {a1, a2}); }
inline bool SkinedWaterTracer_IsComplete(Word self) { return call<bool>(0xBAA510, self); }
inline s32 SkinedWaterTracer_Update(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBAABB0, self, {a1, a2, a3, a4, a5, a6}); }
inline Node* NativeTracerPool_AllocateStaticRawSlot() { return callVia<Node*>(k3_00BAC660, 0xBAC660, 0); }
inline RegisteredType4Tracer* NativeTracer_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<RegisteredType4Tracer*>(k3_00BAD6F0, 0xBAD6F0, self, {a1, a2, a3, a4, a5}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 ProjectileTrace_HitLandingTroops(Word self, Word a1) { return callVia<s32>(k3_00428420, 0x428420, self, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline s32 HitRecord_SetShot(Word self, Word a1) { return call<s32>(0x470350, self, {a1}); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline s32 Plane_BindCrashEffect(Word self) { return call<s32>(0x7BC4E0, self); }
inline s32 Projectile_NotifyEntityHitChain(Word self, Word a1) { return callVia<s32>(k3_0084AFD0, 0x84AFD0, self, {a1}); }
inline Object_10* Projectile_TraceWaterSurfaceEntry(Word self, Word edx_) { return callRegisters<Object_10*>(0x84B380, self, edx_); }
inline Object_10* Projectile_TraceWaterSurfaceExit(Word self, Word edx_) { return callRegistersVia<Object_10*>(k3_0084B4B0, 0x84B4B0, self, edx_); }
inline s32 Projectile_OnImpact(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0084BC60, 0x84BC60, 0, edx_, {a1, a2, a3, a4}); }
}
}
