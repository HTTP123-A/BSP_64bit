// xai4f2f40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai4f2f40e_types.h"

namespace game::xai4f2f40e {
inline float& g_E0830C = global<float>(game::exe::var::data::data_E0830C);
namespace exe {
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline float Segment2f_PointDistance(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00419AB0, game::exe::fn::other::BSP_Segment2f_PointDistance, self, edx_, {a1}); }
inline bool Math_RelativeEqualFloat(Word a1, Word a2) { return callVia<bool>(k3_004F3560, game::exe::fn::other::BSP_Math_RelativeEqualFloat, 0, {a1, a2}); }
inline bool Math_SegmentParameters2D(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_004F3630, game::exe::fn::other::BSP_Math_SegmentParameters2D, self, edx_, {a1, a2, a3, a4}); }
inline bool Math_SegmentCrossing2D(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<bool>(k3_004F3730, game::exe::fn::other::BSP_Math_SegmentCrossing2D, self, edx_, {a1, a2, a3}); }
inline bool Circle2D_TangentPoints(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_004F4430, game::exe::fn::other::BSP_Circle2D_TangentPoints, self, {a1, a2, a3}); }
inline s32 Circle2f_IntersectionsByCenters(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004F4520, game::exe::fn::other::BSP_Circle2f_IntersectionsByCenters, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
