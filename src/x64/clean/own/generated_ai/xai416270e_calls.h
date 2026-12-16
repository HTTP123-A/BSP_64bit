// xai416270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai416270e_types.h"

namespace game::xai416270e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool Geometry_ContainsPoint(Word self, Word a1) { return call<bool>(0x414F50, self, {a1}); }
inline Object_14* AvoidZoneSegment_Initialize(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_00415190, 0x415190, self, {a1, a2}); }
inline bool AvoidZone_ContainsPoint(Word self, Word a1) { return call<bool>(0x416B50, self, {a1}); }
inline bool AvoidZone_SegmentKeepsOut(Word self, Word a1, Word a2) { return callVia<bool>(k3_00416CD0, 0x416CD0, self, {a1, a2}); }
inline bool AvoidZone_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00416DD0, 0x416DD0, self, {a1, a2, a3, a4}); }
inline s32 AvoidZone_ClosestOffsetBoundaryPoint(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x416F30, self, {a1, a2, a3, a4, a5}); }
inline Object_14* AvoidZone_SelectSegmentRunsInBox(Word self, Word a1) { return callVia<Object_14*>(k3_00417630, 0x417630, self, {a1}); }
inline u8 function_4F2B00(Word self, Word a1, Word a2) { return callVia<u8>(k3_004F2B00, 0x4F2B00, self, {a1, a2}); }
inline bool Math_SegmentCrossing2D(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<bool>(0x4F3730, self, edx_, {a1, a2, a3}); }
inline s32 Geometry_CircleSegmentIntersections(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F3BA0, 0x4F3BA0, self, edx_, {a1, a2, a3}); }
}
}
