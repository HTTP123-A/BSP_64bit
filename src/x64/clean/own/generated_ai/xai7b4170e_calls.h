// xai7b4170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b4170e_types.h"

namespace game::xai7b4170e {
constexpr u32 kTable_BotStateRocketAttackRun = game::exe::var::rdata::rdata_D057E8;   // table of functions
constexpr u32 kTable_LandStateObserverVector = game::exe::var::rdata::rdata_CF5C94;   // table of functions
constexpr u32 kTable_Vt00D056D0 = game::exe::var::rdata::rdata_D056D0;   // table of functions
namespace exe {
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, game::exe::fn::ai::BSP_BotApproachTargetRef_PickBodyFrameAimOffset, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BotApproachRocket_SeedGlide(Word self) { return callVia<s32>(k3_007B3EA0, game::exe::fn::weapons::BSP_BotApproachRocket_SeedGlide, self); }
inline s32 LandStateObserverVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_007B4400, game::exe::fn::other::BSP_LandStateObserverVector_Reserve, self, {a1}); }
inline s32 LandStateObserverVector_Resize(Word self, Word a1) { return callVia<s32>(k3_007B4500, game::exe::fn::other::BSP_LandStateObserverVector_Resize, self, {a1}); }
inline float RocketClass_IgnitionLift(Word self) { return callFloatVia(k3_00809DE0, game::exe::fn::weapons::BSP_RocketClass_IgnitionLift, self); }
inline float Rocket_FlightTimeToRange(Word self, Word a1) { return callFloatVia(k3_00809E10, game::exe::fn::render::BSP_Rocket_FlightTimeToRange, self, {a1}); }
}
}
