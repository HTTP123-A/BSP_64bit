// xai9be150e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9be150e_types.h"

namespace game::xai9be150e {
constexpr u32 kTable_BotApproachMoveTo = game::exe::var::rdata::rdata_D209CC;   // table of functions
constexpr u32 kTable_BotStateMoveToCircle = game::exe::var::rdata::rdata_D20A9C;   // table of functions
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kText_altOffset = game::exe::var::text::altOffset;   // "altOffset"
constexpr u32 kText_closingComplete = game::exe::var::text::closingComplete;   // "closingComplete"
constexpr u32 kText_closingTime = game::exe::var::text::closingTime;   // "closingTime"
constexpr u32 kText_diffAlt = game::exe::var::text::diffAlt;   // "diffAlt"
constexpr u32 kText_follow_2f_2f = game::exe::var::text::follow_2f_2f;   // "follow: %.2f  %.2f"
constexpr u32 kText_minAlt = game::exe::var::text::minAlt;   // "minAlt"
constexpr u32 kText_refDist = game::exe::var::text::refDist;   // "refDist"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
constexpr u32 kText_targetentity = game::exe::var::text::targetentity;   // "targetentity"
constexpr u32 kText_targetpos = game::exe::var::text::targetpos;   // "targetpos"
constexpr u32 kText_updateTrgPosTimer = game::exe::var::text::updateTrgPosTimer;   // "_updateTrgPosTimer"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline float& g_F8A544 = global<float>(game::exe::var::data::data_F8A544);
inline float& g_F8A548 = global<float>(game::exe::var::data::data_F8A548);
inline float& g_F8A54C = global<float>(game::exe::var::data::data_F8A54C);
inline float& g_F8A550 = global<float>(game::exe::var::data::data_F8A550);
inline u8& g_F8A554 = global<u8>(game::exe::var::data::data_F8A554);
inline float& g_F8A558 = global<float>(game::exe::var::data::data_F8A558);
inline float& g_F8A55C = global<float>(game::exe::var::data::data_F8A55C);
inline float& g_F8A560 = global<float>(game::exe::var::data::data_F8A560);
inline float& g_F8A564 = global<float>(game::exe::var::data::data_F8A564);
inline u32& g_F8A568 = global<u32>(game::exe::var::data::data_F8A568);
inline float& g_F8A56C = global<float>(game::exe::var::data::data_F8A56C);
inline float& g_F8A570 = global<float>(game::exe::var::data::data_F8A570);
inline float& g_F8A574 = global<float>(game::exe::var::data::data_F8A574);
inline float& g_F8A578 = global<float>(game::exe::var::data::data_F8A578);
inline u8& g_F8A57C = global<u8>(game::exe::var::data::data_F8A57C);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline BotPathLegManager* BotPathLegManager_Get(Word self) { return callVia<BotPathLegManager*>(k3_009BD400, game::exe::fn::other::BSP_BotPathLegManager_Get, self); }
inline BotFollowParameters* BotFollowParameters_Copy(Word self, Word a1) { return callVia<BotFollowParameters*>(k3_009BE150, game::exe::fn::other::BSP_BotFollowParameters_Copy, self, {a1}); }
inline s32 BotApproach_RefreshTarget(Word self) { return callVia<s32>(k3_009BEBA0, game::exe::fn::ai::BSP_BotApproach_RefreshTarget, self); }
inline float BotState_BlendDesiredSpeed(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_009BECD0, game::exe::fn::other::BSP_BotState_BlendDesiredSpeed, self, {a1, a2, a3}); }
inline float BotApproachMoveTo_TargetSpeed(Word self) { return callFloatVia(k3_009C23B0, game::exe::fn::ai::BSP_BotApproachMoveTo_TargetSpeed, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float BotPathLegManager_Altitude(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_009FC260, game::exe::fn::other::BSP_BotPathLegManager_Altitude, self, {a1, a2, a3}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FD050, game::exe::fn::other::BSP_BotApproach_RefreshPathLeg, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, game::exe::fn::files::BSP_ArchiveWriterRef_Destroy, self); }
inline s32 TimeFreqPair_Read(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00410D80, game::exe::fn::other::BSP_TimeFreqPair_Read, self, {a1, a2, a3}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline PlaneSquadron* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<PlaneSquadron*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline Object_22* GameTuning_GetSingleton(Word self) { return callVia<Object_22*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return callVia<s32>(k3_004BEF00, game::exe::fn::other::BSP_InterfaceRequest_Construct, self, {a1}); }
template <class... A> s32 DiagnosticPrintf(A... a) { return callVia<s32>(k3_004C7070, game::exe::fn::other::BSP_DiagnosticPrintf, 0, {Word(a)...}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline float Vector3_CompassHeading(Word self) { return callFloatVia(k3_007B4E90, game::exe::fn::other::BSP_Vector3_CompassHeading, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, game::exe::fn::planes::numberPlanes, self, {Word(a)...}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_Circle64(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00860710, game::exe::fn::render::BSP_DebugDraw_Circle64, self, edx_, {a1}); }
inline PlaneSquadron* DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<PlaneSquadron*>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
}
}
