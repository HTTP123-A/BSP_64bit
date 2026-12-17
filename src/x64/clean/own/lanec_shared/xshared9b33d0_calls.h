// xshared9b33d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared9b33d0_types.h"

namespace game::xshared9b33d0 {
constexpr u32 kTable_BotApproachLevelBomb = game::exe::var::rdata::rdata_D200A8;   // table of functions
constexpr u32 kText_attackDist = game::exe::var::text::attackDist;   // "attackDist"
constexpr u32 kText_bayDoorState = game::exe::var::text::bayDoorState;   // "bayDoorState"
constexpr u32 kText_calcHitPos = game::exe::var::text::calcHitPos;   // "calcHitPos"
constexpr u32 kText_currentAvoidFlag = game::exe::var::text::currentAvoidFlag;   // "currentAvoidFlag"
constexpr u32 kText_insideAttackRange = game::exe::var::text::insideAttackRange;   // "insideAttackRange"
constexpr u32 kText_releaseError = game::exe::var::text::releaseError;   // "releaseError"
constexpr u32 kText_releaseTime = game::exe::var::text::releaseTime;   // "releaseTime"
constexpr u32 kText_startDist = game::exe::var::text::startDist;   // "startDist"
constexpr u32 kText_stop = game::exe::var::text::stop;   // "stop"
constexpr u32 kText_targetDist = game::exe::var::text::targetDist;   // "targetDist"
constexpr u32 kText_targetHdg = game::exe::var::text::targetHdg;   // "targetHdg"
constexpr u32 kText_targetLock = game::exe::var::text::targetLock_D1FB5C;   // "targetLock"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
namespace exe {
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, game::exe::fn::other::BSP_BotStateFollow_Exit, self); }
inline s32 BotStateMoveTo_Tick(Word self, Word a1) { return callVia<s32>(k3_009C18C0, game::exe::fn::other::BSP_BotStateMoveTo_Tick, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 BotApproachTargetRef_Save(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FACC0, game::exe::fn::ai::BSP_BotApproachTargetRef_Save, self, {a1, a2, a3}); }
inline s32 BotApproachTargetRef_ConstructFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009FB3E0, game::exe::fn::ai::BSP_BotApproachTargetRef_ConstructFromStream, self, {a1, a2, a3}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, self, {a1, a2, a3, a4}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline Object_13* operator_new(Word a1) { return call<Object_13*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_9* GameTuning_GetSingleton(Word self) { return callVia<Object_9*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 TargetDescriptor_ResolvePosition(Word self, Word a1) { return callVia<s32>(k3_006F7DD0, game::exe::fn::orderTarget::position, self, {a1}); }
inline TargetDescriptor* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<TargetDescriptor*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline bool PlaneSquadron_AnyCanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007ED790, game::exe::fn::planeSquadron::anyCanDropOrdnance, self, {a1}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007F0280, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, self, {a1, a2, a3, a4, a5, a6}); }
}
}
