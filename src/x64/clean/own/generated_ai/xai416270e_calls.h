// xai416270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai416270e_types.h"

namespace game::xai416270e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool Geometry_ContainsPoint(Word self, Word a1) { return callVia<bool>(k3_00414F50, game::exe::fn::other::BSP_Geometry_ContainsPoint, self, {a1}); }
inline Object_14* AvoidZoneSegment_Initialize(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_00415190, game::exe::fn::ai::BSP_AvoidZoneSegment_Initialize, self, {a1, a2}); }
inline bool AvoidZone_ContainsPoint(Word self, Word a1) { return callVia<bool>(k3_00416B50, game::exe::fn::ai::BSP_AvoidZone_ContainsPoint, self, {a1}); }
inline bool AvoidZone_SegmentKeepsOut(Word self, Word a1, Word a2) { return callVia<bool>(k3_00416CD0, game::exe::fn::ai::BSP_AvoidZone_SegmentKeepsOut, self, {a1, a2}); }
inline bool AvoidZone_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00416DD0, game::exe::fn::ai::BSP_AvoidZone_SegmentHit, self, {a1, a2, a3, a4}); }
inline s32 AvoidZone_ClosestOffsetBoundaryPoint(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00416F30, game::exe::fn::ai::BSP_AvoidZone_ClosestOffsetBoundaryPoint, self, {a1, a2, a3, a4, a5}); }
inline Object_14* AvoidZone_SelectSegmentRunsInBox(Word self, Word a1) { return callVia<Object_14*>(k3_00417630, game::exe::fn::ai::BSP_AvoidZone_SelectSegmentRunsInBox, self, {a1}); }
inline u8 function_4F2B00(Word self, Word a1, Word a2) { return callVia<u8>(k3_004F2B00, game::exe::fn::AI::fn_4F2B00, self, {a1, a2}); }
inline bool Math_SegmentCrossing2D(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<bool>(k3_004F3730, game::exe::fn::other::BSP_Math_SegmentCrossing2D, self, edx_, {a1, a2, a3}); }
inline s32 Geometry_CircleSegmentIntersections(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F3BA0, game::exe::fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0, self, edx_, {a1, a2, a3}); }
}
}
