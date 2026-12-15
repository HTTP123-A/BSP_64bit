// xai9a31a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9a31a0e_types.h"

namespace game::xai9a31a0e {
constexpr u32 kTable_BotApproachDepthCharge = 0xD1F620;   // table of functions
constexpr u32 kTable_BotStateDepthChargeAttackRun = 0xD1F64C;   // table of functions
constexpr u32 kText_targetLock = 0xD1F624;   // "_targetLock"
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloat(0x99B630, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloat(0x9A1A20, self); }
inline s32 BotApproachDepthCharge_PickAimOffset(Word self) { return call<s32>(0x9A31A0, self); }
inline s32 BotApproachDepthCharge_UpdateStickHalfLength(Word self) { return call<s32>(0x9A3290, self); }
inline s32 BotApproachDepthCharge_UpdateFallLead(Word self) { return call<s32>(0x9A3300, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return call<s32>(0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return call<s32>(0x9FA260, self); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return call<s32>(0x9FA380, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return call<s32>(0x9FABE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return call<s32>(0x9FB200, self, {a1}); }
inline s32 BotApproachTargetRef_ConstructFromStream(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9FB3E0, self, {a1, a2, a3}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return call<s32>(0x9FB800, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x9FBA50, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return call<Object_6*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline s32 FollowObserverMember_Destroy(Word self) { return call<s32>(0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Unit_CountRemainingOrdnanceRounds(Word self) { return call<s32>(0x7C1DB0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloat(0x7C47F0, self); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
}
}
