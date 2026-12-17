// xai9cdd00_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9cdd00_types.h"

namespace game::xai9cdd00 {
constexpr u32 kText_torpedo = game::exe::var::text::torpedo;   // "torpedo"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, game::exe::fn::other::BSP_BotStateFollow_Exit, self); }
inline s32 BotStateTorpedoGoAway_UpdateGeometry(Word self) { return callVia<s32>(k3_009D0C10, game::exe::fn::weapons::BSP_BotStateTorpedoGoAway_UpdateGeometry, self); }
inline s32 BotApproachTorpedo_UpdateRunTime(Word self) { return callVia<s32>(k3_009D1360, game::exe::fn::weapons::BSP_BotApproachTorpedo_UpdateRunTime, self); }
inline float BotApproachTorpedo_TimeToTarget(Word self) { return callFloatVia(k3_009D1500, game::exe::fn::weapons::BSP_BotApproachTorpedo_TimeToTarget, self); }
inline s32 ReleaseTimer_Tick(Word self, Word a1) { return callVia<s32>(k3_009FA3A0, game::exe::fn::app::BSP_ReleaseTimer_Tick, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline u32 EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<u32>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline Object_8* GameTuning_GetSingleton(Word self) { return callVia<Object_8*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007F0280, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, self, {a1, a2, a3, a4, a5, a6}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
}
}
