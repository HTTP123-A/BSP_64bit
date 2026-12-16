// xai9b33a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b33a0e_types.h"

namespace game::xai9b33a0e {
constexpr u32 kText_airBaseEntity = 0xD1FE78;   // "airBaseEntity"
constexpr u32 kText_approachAngle = 0xD1FE50;   // "approachAngle"
constexpr u32 kText_approachPitch = 0xD1FE40;   // "approachPitch"
constexpr u32 kText_standbyheightadd = 0xD1FE2C;   // "standbyheightadd"
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
constexpr u32 kText_updateLandQueueTimer = 0xD1FE60;   // "updateLandQueueTimer"
namespace exe {
inline s32 BotTask_SetOwner25C(Word self, Word a1) { return callVia<s32>(k3_0099B650, 0x99B650, self, {a1}); }
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline BotStateFollow* BotTaskLand_PickCruiseState(Word self) { return callVia<BotStateFollow*>(k3_009AFA50, 0x9AFA50, self); }
inline s32 BotApproachLand_Geometry(Word self, Word a1) { return call<s32>(0x9AFAF0, self, {a1}); }
inline Object_5* BotApproachLand_ValidateSite(Word self) { return callVia<Object_5*>(k3_009B34D0, 0x9B34D0, self); }
inline s32 BotTaskLand_SwitchState(Word self, Word a1) { return call<s32>(0x9B3680, self, {a1}); }
inline s32 BotApproachLand_Save(Word self, Word a1) { return callVia<s32>(k3_009B37F0, 0x9B37F0, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, 0x9BEAA0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 TimeFreqPair_Write(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00410E00, 0x410E00, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, 0x411450, self, {a1, a2}); }
inline Object_5* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_5*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_19* GameTuning_GetSingleton(Word self) { return call<Object_19*>(0x42E740, self); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, 0x465080, self, {a1, a2}); }
inline Object_5* CommandTarget_ResolveObject(Word self) { return callVia<Object_5*>(k3_00521EA0, 0x521EA0, self); }
inline s32 AirOpsHolder_DebugDrawRunwayDistances(Word self) { return call<s32>(0x6C2400, self); }
inline bool AirOps_SquadronNotExcluded(Word self, Word a1) { return callVia<bool>(k3_006C4790, 0x6C4790, self, {a1}); }
inline s32 AirOps_RequestLanding(Word self, Word a1, Word a2) { return callVia<s32>(k3_006C54C0, 0x6C54C0, self, {a1, a2}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, 0x71D810, self, {a1}); }
inline Object_5* WeaponDirector_IssueCommand(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_0071ECF0, 0x71ECF0, self, {a1, a2}); }
inline s32 DebugDraw_CircleWithHeading(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8608B0, self, {a1, a2, a3, a4}); }
}
}
