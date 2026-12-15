#pragma once
#include "h9c9990_types.h"

namespace game::h9c9990 {

namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloat(0x99B630, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return call<s32>(0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return call<s32>(0x9FB800, self, {a1, a2}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return call<Object_6*>(0x42E740, self); }
}
}
