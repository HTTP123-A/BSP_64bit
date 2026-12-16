// xai9cdd00_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9cdd00_types.h"

namespace game::xai9cdd00 {
constexpr u32 kText_torpedo = 0xCFB414;   // "torpedo"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, 0x9BDE40, self); }
inline s32 BotStateTorpedoGoAway_UpdateGeometry(Word self) { return callVia<s32>(k3_009D0C10, 0x9D0C10, self); }
inline s32 BotApproachTorpedo_UpdateRunTime(Word self) { return call<s32>(0x9D1360, self); }
inline float BotApproachTorpedo_TimeToTarget(Word self) { return callFloatVia(k3_009D1500, 0x9D1500, self); }
inline s32 ReleaseTimer_Tick(Word self, Word a1) { return call<s32>(0x9FA3A0, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, 0x9FBA50, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline u32 EntityPose_GetWorldPositionRefreshed(Word self) { return call<u32>(0x427EB0, self); }
inline Object_8* GameTuning_GetSingleton(Word self) { return call<Object_8*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, 0x7BBBA0, self); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
}
}
