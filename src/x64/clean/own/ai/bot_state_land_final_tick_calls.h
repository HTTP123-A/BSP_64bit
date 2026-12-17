#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_state_land_final_tick_types.h"

namespace game::ai_bot_state_land_final_tick {

namespace exe {
inline float BotApproachLand_MinSpeed(Word self) { return callFloatVia(k3_009B1300, game::exe::fn::other::BSP_BotApproachLand_MinSpeed, self); }
inline s32 BotStateLandBegin_Steer(Word self, Word a1) { return callVia<s32>(k3_009B1420, game::exe::fn::other::BSP_BotStateLandBegin_Steer, self, {a1}); }
inline void landingSpeedLimit(Word command) { callWith<s32>(game::exe::fn::mod::landingSpeedLimit, {{&Cpu::eax, command}}, {}); }        // a patch of the mod (JETLAND): keeps all registers
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_4* GameTuning_GetSingleton(Word self) { return callVia<Object_4*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline bool AirOpsHolder_OverRunway(Word self, Word a1, Word a2) { return callVia<bool>(k3_006BC530, game::exe::fn::planes::overRunwayAt, self, {a1, a2}); }
inline bool Plane_GearIsDown(Word self) { return callVia<bool>(k3_007B8D70, game::exe::fn::planes::BSP_Plane_GearIsDown, self); }
}
}
