// xai417ca0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai417ca0e_types.h"

namespace game::xai417ca0e {
constexpr u32 kTable_AvoidZoneGroup = 0xCE3858;   // table of functions
namespace exe {
inline Object_22* operator_new(Word a1) { return call<Object_22*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow_4120D0(Word self, Word a1) { return call<AvoidZoneGroup*>(0x4120D0, self, {a1}); }
inline AvoidZoneGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return call<AvoidZoneGroup*>(0x412120, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloat(0x414C60, self); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return call<s32>(0x4158A0, self); }
inline s32 AvoidZone_ClearOwnedCornerRecords(Word self) { return call<s32>(0x4167C0, self); }
inline bool AvoidZone_ContainsPoint(Word self, Word a1) { return call<bool>(0x416B50, self, {a1}); }
inline s32 AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return call<s32>(0x4178F0, self, {a1}); }
inline bool AvoidZoneGroup_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x4179D0, self, {a1, a2, a3, a4, a5}); }
inline s32 AvoidZoneGroup_OffsetPointSequential(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x417B10, self, {a1, a2, a3, a4}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline float Segment2f_PointDistance(Word self, Word edx_, Word a1) { return callFloatRegisters(0x419AB0, self, edx_, {a1}); }
inline bool Math_SegmentParameters2D(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<bool>(0x4F3630, self, edx_, {a1, a2, a3, a4}); }
}
}
