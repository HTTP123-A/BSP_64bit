#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9cadb0_types.h"

namespace game::h9cadb0 {

namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline float BotApproachStrafe_HorizontalDistanceToAim(Word self) { return callFloat(0x9CAD00, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, 0x9FBA50, self, {a1, a2, a3, a4}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return call<Object_6*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
}
}
