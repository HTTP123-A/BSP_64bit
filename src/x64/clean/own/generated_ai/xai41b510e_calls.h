// xai41b510e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai41b510e_types.h"

namespace game::xai41b510e {
constexpr u32 kTable_AvoidZoneGroup = game::exe::var::rdata::rdata_CE3858;   // table of functions
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
namespace exe {
inline Ref<Object_12>* operator_new(Word a1) { return call<Ref<Object_12>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 Geometry_IncludePoint(Word self, Word a1) { return callVia<s32>(k3_00415010, game::exe::fn::other::BSP_Geometry_IncludePoint, self, {a1}); }
inline s32 AvoidZone_ClearOwnedCornerRecords(Word self) { return callVia<s32>(k3_004167C0, game::exe::fn::ai::BSP_AvoidZone_ClearOwnedCornerRecords, self); }
inline bool AvoidZone_DeriveCornerGeometryAndWinding(Word self, Word a1) { return callVia<bool>(k3_0041A200, game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding, self, {a1}); }
inline s32 AvoidZone_ClipWorldBoundsAndRebuildCorners(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041A540, game::exe::fn::ai::BSP_AvoidZone_ClipWorldBoundsAndRebuildCorners, self, {a1, a2}); }
inline bool AvoidZone_CircleArcHit(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0041AC60, game::exe::fn::ai::BSP_AvoidZone_CircleArcHit, self, {a1, a2, a3, a4}); }
inline float AvoidZone_DistanceAndBoundaryDirection(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_0041AEA0, game::exe::fn::ai::BSP_AvoidZone_DistanceAndBoundaryDirection, self, {a1, a2, a3}); }
inline float AvoidZone_DistanceWithinSlack(Word self, Word a1, Word a2) { return callFloatVia(k3_0041B120, game::exe::fn::ai::BSP_AvoidZone_DistanceWithinSlack, self, {a1, a2}); }
inline s32 STL_Pod12Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0041C970, game::exe::fn::app::STL_Pod12Range_UninitializedFillN_0041C970, self, edx_, {a1, a2, a3, a4}); }
inline AvoidZone* AvoidZone_ConstructFromScenePath(Word self, Word a1, Word a2) { return callVia<AvoidZone*>(k3_0041CCD0, game::exe::fn::ai::BSP_AvoidZone_ConstructFromScenePath, self, {a1, a2}); }
inline s32 AvoidZoneGroup_Clear(Word self) { return callVia<s32>(k3_0041D0C0, game::exe::fn::ai::BSP_AvoidZoneGroup_Clear, self); }
inline ScenePath* Entity_PathInterfaceForKind(Word self) { return callVia<ScenePath*>(k3_007AC9D0, game::exe::fn::entity::pathOf, self); }
inline Vec3* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_007AF800, game::exe::fn::planes::pointOfPath, self, {a1, a2}); }
inline Object_14* EntityAncestor(Word self, Word a1) { return callVia<Object_14*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
}
}
