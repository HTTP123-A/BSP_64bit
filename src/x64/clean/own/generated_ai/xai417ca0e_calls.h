// xai417ca0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai417ca0e_types.h"

namespace game::xai417ca0e {
constexpr u32 kTable_AvoidZoneGroup = game::exe::var::rdata::rdata_CE3858;   // table of functions
namespace exe {
inline Object_22* operator_new(Word a1) { return call<Object_22*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow_4120D0(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_004120D0, game::exe::fn::zones::ofKind, self, {a1}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<AvoidZoneGroup*>(k3_00412120, game::exe::fn::ai::BSP_AvoidZoneManager_GroupForLayerOrBelow, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return callVia<s32>(k3_004158A0, game::exe::fn::ai::BSP_AvoidZoneSegmentList_Clear, self); }
inline s32 AvoidZone_ClearOwnedCornerRecords(Word self) { return callVia<s32>(k3_004167C0, game::exe::fn::ai::BSP_AvoidZone_ClearOwnedCornerRecords, self); }
inline bool AvoidZone_ContainsPoint(Word self, Word a1) { return callVia<bool>(k3_00416B50, game::exe::fn::ai::BSP_AvoidZone_ContainsPoint, self, {a1}); }
inline s32 AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return callVia<s32>(k3_004178F0, game::exe::fn::avoidZoneGroup::zoneContainingPoint, self, {a1}); }
inline bool AvoidZoneGroup_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_004179D0, game::exe::fn::ai::BSP_AvoidZoneGroup_SegmentHit, self, {a1, a2, a3, a4, a5}); }
inline s32 AvoidZoneGroup_OffsetPointSequential(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00417B10, game::exe::fn::avoidZoneGroup::offsetPointSequential, self, {a1, a2, a3, a4}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline float Segment2f_PointDistance(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00419AB0, game::exe::fn::other::BSP_Segment2f_PointDistance, self, edx_, {a1}); }
inline bool Math_SegmentParameters2D(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_004F3630, game::exe::fn::other::BSP_Math_SegmentParameters2D, self, edx_, {a1, a2, a3, a4}); }
}
}
