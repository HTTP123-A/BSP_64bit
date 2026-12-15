// xai9b09a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9b09a0e_types.h"

namespace game::xai9b09a0e {
constexpr u32 kTable_BotApproachLand = 0xD1FF88;   // table of functions
constexpr u32 kTable_BotApproachLand_ = 0xD1FF84;   // table of functions
constexpr u32 kTable_BotApproachLand__ = 0xD1FEA4;   // table of functions
constexpr u32 kTable_BotApproachLand___ = 0xD1FEF4;   // table of functions
constexpr u32 kTable_BotApproachLand____ = 0xD1FF14;   // table of functions
constexpr u32 kTable_BotApproachLand_____ = 0xD1FF44;   // table of functions
constexpr u32 kTable_BotApproachLand______ = 0xD1FF60;   // table of functions
constexpr u32 kTable_BotApproachLand_______ = 0xD1FED4;   // table of functions
constexpr u32 kTable_BotTaskLand = 0xD1FFA0;   // table of functions
constexpr u32 kTable_BotTaskLand_ = 0xD1FF94;   // table of functions
constexpr u32 kTable_BotTaskLand__ = 0xD1FF90;   // table of functions
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return call<s32>(0x99C6F0, self, {a1, a2}); }
inline s32 LandApproach_RegisterStates(Word self) { return call<s32>(0x9AF9A0, self); }
inline s32 BotApproachLand_Geometry(Word self, Word a1) { return call<s32>(0x9AFAF0, self, {a1}); }
inline s32 BotApproachLand_ConstructLower(Word self, Word a1, Word a2) { return call<s32>(0x9AFE70, self, {a1, a2}); }
inline s32 BotApproachLand_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x9AFFF0, self, {a1, a2}); }
inline bool LandTarget_IsKind9(Word self) { return call<bool>(0x9B1E30, self); }
inline BotApproachLand* BotApproachLand_ConstructComposite(Word self, Word a1, Word a2) { return call<BotApproachLand*>(0x9B2E50, self, {a1, a2}); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x9C2B80, self, {a1, a2, a3, a4}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return call<s32>(0x9F9980, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return call<s32>(0x9FB800, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_Construct(Word self) { return call<s32>(0x411E20, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloat(0x42BE90, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline Vec3* AirOpsHolder_LocalLessT(Word self, Word a1, Word a2) { return call<Vec3*>(0x6BCC90, self, {a1, a2}); }
inline s32 AirOpsBlock_ReleaseLandingRecord(Word self, Word a1) { return call<s32>(0x6BCE60, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return call<bool>(0x7B8AD0, self); }
inline s32 Math_HeadingToDirectionXZ(Word self, Word a1) { return call<s32>(0x7BA2E0, self, {a1}); }
inline s32 Plane_ArmDirectionHoldHeadingScaled(Word self, Word a1, Word a2) { return call<s32>(0x7C07A0, self, {a1, a2}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloat(0x7C47F0, self); }
inline float PlaneClass_MinControlSpeed(Word self) { return callFloat(0x7C4810, self); }
inline float PlaneFlight_ForwardSpeed(Word self) { return callFloat(0x7D99C0, self); }
}
}
