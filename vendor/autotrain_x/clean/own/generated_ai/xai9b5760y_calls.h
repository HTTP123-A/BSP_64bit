// xai9b5760y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai9b5760y_types.h"

namespace game::xai9b5760y {

namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloat(0x99B630, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return call<s32>(0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return call<s32>(0x9FB800, self, {a1, a2}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloat(0x9FD570, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return call<Object_8*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
}
}
