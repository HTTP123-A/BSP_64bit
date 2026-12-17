// xai9b09a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b09a0e_types.h"

namespace game::xai9b09a0e {
constexpr u32 kTable_BotApproachLand = game::exe::var::rdata::rdata_D1FF88;   // table of functions
constexpr u32 kTable_BotApproachLand_ = game::exe::var::rdata::rdata_D1FF84;   // table of functions
constexpr u32 kTable_BotApproachLand__ = game::exe::var::rdata::rdata_D1FEA4;   // table of functions
constexpr u32 kTable_BotApproachLand___ = game::exe::var::rdata::rdata_D1FEF4;   // table of functions
constexpr u32 kTable_BotApproachLand____ = game::exe::var::rdata::rdata_D1FF14;   // table of functions
constexpr u32 kTable_BotApproachLand_____ = game::exe::var::rdata::rdata_D1FF44;   // table of functions
constexpr u32 kTable_BotApproachLand______ = game::exe::var::rdata::rdata_D1FF60;   // table of functions
constexpr u32 kTable_BotApproachLand_______ = game::exe::var::rdata::rdata_D1FED4;   // table of functions
constexpr u32 kTable_BotTaskLand = game::exe::var::rdata::rdata_D1FFA0;   // table of functions
constexpr u32 kTable_BotTaskLand_ = game::exe::var::rdata::rdata_D1FF94;   // table of functions
constexpr u32 kTable_BotTaskLand__ = game::exe::var::rdata::rdata_D1FF90;   // table of functions
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 LandApproach_RegisterStates(Word self) { return callVia<s32>(k3_009AF9A0, game::exe::fn::other::BSP_LandApproach_RegisterStates, self); }
inline s32 BotApproachLand_Geometry(Word self, Word a1) { return callVia<s32>(k3_009AFAF0, game::exe::fn::other::BSP_BotApproachLand_Geometry, self, {a1}); }
inline s32 BotApproachLand_ConstructLower(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AFE70, game::exe::fn::other::BSP_BotApproachLand_ConstructLower, self, {a1, a2}); }
inline s32 BotApproachLand_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009AFFF0, game::exe::fn::files::BSP_BotApproachLand_ConstructFromStream, self, {a1, a2}); }
inline bool LandTarget_IsKind9(Word self) { return callVia<bool>(k3_009B1E30, game::exe::fn::models::BSP_LandTarget_IsKind9, self); }
inline BotApproachLand* BotApproachLand_ConstructComposite(Word self, Word a1, Word a2) { return callVia<BotApproachLand*>(k3_009B2E50, game::exe::fn::other::BSP_BotApproachLand_ConstructComposite, self, {a1, a2}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2B80, game::exe::fn::other::BSP_BotState_ConstructBase, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline Vec3* AirOpsHolder_LocalLessT(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_006BCC90, game::exe::fn::planes::fromTouchdown, self, {a1, a2}); }
inline s32 AirOpsBlock_ReleaseLandingRecord(Word self, Word a1) { return callVia<s32>(k3_006BCE60, game::exe::fn::planes::BSP_AirOpsBlock_ReleaseLandingRecord, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline s32 Math_HeadingToDirectionXZ(Word self, Word a1) { return callVia<s32>(k3_007BA2E0, game::exe::fn::other::BSP_Math_HeadingToDirectionXZ, self, {a1}); }
inline s32 Plane_ArmDirectionHoldHeadingScaled(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C07A0, game::exe::fn::planes::BSP_Plane_ArmDirectionHoldHeadingScaled, self, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloatVia(k3_007C4810, game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, self); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloatVia(k3_007D99C0, game::exe::fn::planes::forwardSpeed, self); }
}
}
