// xai80b310_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai80b310_types.h"

namespace game::xai80b310 {
inline float& g_E0B510 = global<float>(game::exe::var::data::data_E0B510);
inline float& g_E0B514 = global<float>(game::exe::var::data::data_E0B514);
inline float& g_E0B518 = global<float>(game::exe::var::data::data_E0B518);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(game::exe::var::theGame);
inline float& g_F87500 = global<float>(game::exe::var::data::data_F87500);
inline float& g_F87504 = global<float>(game::exe::var::data::data_F87504);
inline float& g_F87508 = global<float>(game::exe::var::data::data_F87508);
inline u8& g_F8750C = global<u8>(game::exe::var::data::data_F8750C);
inline s32& g_F87510 = global<s32>(game::exe::var::data::data_F87510);
inline float& g_F87514 = global<float>(game::exe::var::data::data_F87514);
inline float& g_F87518 = global<float>(game::exe::var::data::data_F87518);
inline float& g_F8751C = global<float>(game::exe::var::data::data_F8751C);
inline u8& g_F87520 = global<u8>(game::exe::var::data::data_F87520);
inline s32& g_F87524 = global<s32>(game::exe::var::data::data_F87524);
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, game::exe::fn::other::BSP_Math_ClampInPlace, self, edx_, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline u8 GunBot_AngleWithinTolerance(Word a1, Word a2, Word a3) { return callVia<u8>(k3_006DEE40, game::exe::fn::weapons::BSP_GunBot_AngleWithinTolerance, 0, {a1, a2, a3}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return callVia<s32>(k3_0077E830, game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, self); }
inline s32 TurnPathPlanner_WrapAngle(Word self) { return callVia<s32>(k3_0080B190, game::exe::fn::ai::BSP_TurnPathPlanner_WrapAngle, self); }
inline s32 TurnPathSegmentEndPoint(Word self, Word a1) { return callVia<s32>(k3_0080B1F0, game::exe::fn::other::BSP_TurnPathSegmentEndPoint, self, {a1}); }
inline float TurnPathPlanner_PathLength(Word self) { return callFloatVia(k3_0080B310, game::exe::fn::ai::BSP_TurnPathPlanner_PathLength, self); }
inline bool TurnPathCircleReachesGoal(Word self, Word edx_) { return callRegistersVia<bool>(k3_0080B530, game::exe::fn::other::BSP_TurnPathCircleReachesGoal, self, edx_); }
inline s32 TurnPathApplyClimb(Word self) { return callVia<s32>(k3_0080B690, game::exe::fn::other::BSP_TurnPathApplyClimb, self); }
inline s32 AlignedBufferReserve(Word self, Word a1) { return callVia<s32>(k3_0080B7D0, game::exe::fn::other::BSP_AlignedBufferReserve, self, {a1}); }
inline TurnPathSegment* TurnPathSegment_Copy(Word self, Word a1) { return callVia<TurnPathSegment*>(k3_0080B890, game::exe::fn::other::BSP_TurnPathSegment_Copy, self, {a1}); }
inline BSP* TurnPathTangentPoints(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<BSP*>(k3_0080BA00, game::exe::fn::other::BSP_TurnPathTangentPoints, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 TMPL_Array44_Reserve(Word self, Word a1) { return callVia<s32>(k3_0080BC20, game::exe::fn::other::TMPL_Array44_Reserve_0080BC20, self, {a1}); }
inline s32 AlignedBufferPush(Word self, Word a1) { return callVia<s32>(k3_0080BCB0, game::exe::fn::other::BSP_AlignedBufferPush, self, {a1}); }
inline s32 TMPL_DList_Clear(Word self) { return callVia<s32>(k3_0080BD40, game::exe::fn::other::TMPL_DList_Clear_0080BD40, self); }
inline s32 TurnPathCandidateListPush(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0080BEA0, game::exe::fn::other::BSP_TurnPathCandidateListPush, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 TurnPathCircleToCircleCandidates(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0080C060, game::exe::fn::other::BSP_TurnPathCircleToCircleCandidates, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline BSP* SegmentArrayAssign(Word self, Word a1) { return callVia<BSP*>(k3_0080C750, game::exe::fn::other::BSP_SegmentArrayAssign, self, {a1}); }
inline BSP* TurnPathAssign(Word self, Word ebx_, Word a1) { return callWith<BSP*>(game::exe::fn::other::BSP_TurnPathAssign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 TurnPathPlanner_AddCircleToPointCandidate(Word self, Word edx_) { return callRegistersVia<s32>(k3_0080C8C0, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToPointCandidate, self, edx_); }
inline s32 TurnPathPlanner_AddCircleToCircleCandidate(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0080CA60, game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 WeaponDirector_Construct(Word self, Word a1) { return callVia<s32>(k3_008366D0, game::exe::fn::weapons::BSP_WeaponDirector_Construct, self, {a1}); }
inline s32 TurningGun_WriteSnapshotFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00859B10, game::exe::fn::weapons::BSP_TurningGun_WriteSnapshotFields, self, {a1, a2}); }
inline bool Unit_InstantiateClassDevices(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0095A880, game::exe::fn::planes::addDevices, self, {a1, a2, a3}); }
}
}
