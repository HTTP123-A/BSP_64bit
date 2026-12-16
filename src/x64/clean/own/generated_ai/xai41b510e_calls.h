// xai41b510e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai41b510e_types.h"

namespace game::xai41b510e {
constexpr u32 kTable_AvoidZoneGroup = 0xCE3858;   // table of functions
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
namespace exe {
inline Ref<Object_12>* operator_new(Word a1) { return call<Ref<Object_12>*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 Geometry_IncludePoint(Word self, Word a1) { return callVia<s32>(k3_00415010, 0x415010, self, {a1}); }
inline s32 AvoidZone_ClearOwnedCornerRecords(Word self) { return callVia<s32>(k3_004167C0, 0x4167C0, self); }
inline bool AvoidZone_DeriveCornerGeometryAndWinding(Word self, Word a1) { return callVia<bool>(k3_0041A200, 0x41A200, self, {a1}); }
inline s32 AvoidZone_ClipWorldBoundsAndRebuildCorners(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041A540, 0x41A540, self, {a1, a2}); }
inline bool AvoidZone_CircleArcHit(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0041AC60, 0x41AC60, self, {a1, a2, a3, a4}); }
inline float AvoidZone_DistanceAndBoundaryDirection(Word self, Word a1, Word a2, Word a3) { return callFloat(0x41AEA0, self, {a1, a2, a3}); }
inline float AvoidZone_DistanceWithinSlack(Word self, Word a1, Word a2) { return callFloatVia(k3_0041B120, 0x41B120, self, {a1, a2}); }
inline s32 STL_Pod12Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x41C970, self, edx_, {a1, a2, a3, a4}); }
inline AvoidZone* AvoidZone_ConstructFromScenePath(Word self, Word a1, Word a2) { return call<AvoidZone*>(0x41CCD0, self, {a1, a2}); }
inline s32 AvoidZoneGroup_Clear(Word self) { return callVia<s32>(k3_0041D0C0, 0x41D0C0, self); }
inline ScenePath* Entity_PathInterfaceForKind(Word self) { return callVia<ScenePath*>(k3_007AC9D0, 0x7AC9D0, self); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return call<Vec3*>(0x7AF800, self, {a1, a2}); }
inline Object_14* EntityAncestor(Word self, Word a1) { return callVia<Object_14*>(k3_00923810, 0x923810, self, {a1}); }
}
}
