// xai80b310_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai80b310_types.h"

namespace game::xai80b310 {
inline float& g_E0B510 = global<float>(0xE0B510);
inline float& g_E0B514 = global<float>(0xE0B514);
inline float& g_E0B518 = global<float>(0xE0B518);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(0xE188A8);
inline float& g_F87500 = global<float>(0xF87500);
inline float& g_F87504 = global<float>(0xF87504);
inline float& g_F87508 = global<float>(0xF87508);
inline u8& g_F8750C = global<u8>(0xF8750C);
inline s32& g_F87510 = global<s32>(0xF87510);
inline float& g_F87514 = global<float>(0xF87514);
inline float& g_F87518 = global<float>(0xF87518);
inline float& g_F8751C = global<float>(0xF8751C);
inline u8& g_F87520 = global<u8>(0xF87520);
inline s32& g_F87524 = global<s32>(0xF87524);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(0x42CF10, 0, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline u8 GunBot_AngleWithinTolerance(Word a1, Word a2, Word a3) { return call<u8>(0x6DEE40, 0, {a1, a2, a3}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return call<s32>(0x77E830, self); }
inline s32 TurnPathPlanner_WrapAngle(Word self) { return call<s32>(0x80B190, self); }
inline s32 TurnPathSegmentEndPoint(Word self, Word a1) { return call<s32>(0x80B1F0, self, {a1}); }
inline float TurnPathPlanner_PathLength(Word self) { return callFloat(0x80B310, self); }
inline bool TurnPathCircleReachesGoal(Word self, Word edx_) { return callRegisters<bool>(0x80B530, self, edx_); }
inline s32 TurnPathApplyClimb(Word self) { return call<s32>(0x80B690, self); }
inline s32 AlignedBufferReserve(Word self, Word a1) { return call<s32>(0x80B7D0, self, {a1}); }
inline TurnPathSegment* TurnPathSegment_Copy(Word self, Word a1) { return call<TurnPathSegment*>(0x80B890, self, {a1}); }
inline BSP* TurnPathTangentPoints(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<BSP*>(0x80BA00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 TMPL_Array44_Reserve(Word self, Word a1) { return call<s32>(0x80BC20, self, {a1}); }
inline s32 AlignedBufferPush(Word self, Word a1) { return call<s32>(0x80BCB0, self, {a1}); }
inline s32 TMPL_DList_Clear(Word self) { return call<s32>(0x80BD40, self); }
inline s32 TurnPathCandidateListPush(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x80BEA0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 TurnPathCircleToCircleCandidates(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0x80C060, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline BSP* SegmentArrayAssign(Word self, Word a1) { return call<BSP*>(0x80C750, self, {a1}); }
inline BSP* TurnPathAssign(Word self, Word ebx_, Word a1) { return callWith<BSP*>(0x80C830, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 TurnPathPlanner_AddCircleToPointCandidate(Word self, Word edx_) { return callRegisters<s32>(0x80C8C0, self, edx_); }
inline s32 TurnPathPlanner_AddCircleToCircleCandidate(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0x80CA60, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 WeaponDirector_Construct(Word self, Word a1) { return callVia<s32>(k3_008366D0, 0x8366D0, self, {a1}); }
inline s32 TurningGun_WriteSnapshotFields(Word self, Word a1, Word a2) { return call<s32>(0x859B10, self, {a1, a2}); }
inline bool Unit_InstantiateClassDevices(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0095A880, 0x95A880, self, {a1, a2, a3}); }
}
}
