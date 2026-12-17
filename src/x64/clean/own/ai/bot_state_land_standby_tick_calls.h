#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_state_land_standby_tick_types.h"

namespace game::ai_bot_state_land_standby_tick {

namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float BotApproach_CircleSteer(Word self, Word a1, Word a2, Word a3, Word a4) { return callFloatVia(k3_009FBB20, game::exe::fn::other::BSP_BotApproach_CircleSteer, self, {a1, a2, a3, a4}); }
inline void landingSpeedLimit(Word command) { callWith<s32>(game::exe::fn::mod::landingSpeedLimit, {{&Cpu::eax, command}}, {}); }        // a patch of the mod (JETLAND): keeps all registers
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline Object_9* GameTuning_GetSingleton(Word self) { return callVia<Object_9*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
}
}
