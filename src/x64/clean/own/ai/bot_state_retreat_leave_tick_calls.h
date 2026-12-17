#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_state_retreat_leave_tick_types.h"

namespace game::ai_bot_state_retreat_leave_tick {

namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return callVia<Object_6*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
}
}
