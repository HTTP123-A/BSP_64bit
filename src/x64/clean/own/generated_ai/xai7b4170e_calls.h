// xai7b4170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b4170e_types.h"

namespace game::xai7b4170e {
constexpr u32 kTable_BotStateRocketAttackRun = 0xD057E8;   // table of functions
constexpr u32 kTable_LandStateObserverVector = 0xCF5C94;   // table of functions
constexpr u32 kTable_Vt00D056D0 = 0xD056D0;   // table of functions
namespace exe {
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, 0x9FA260, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BotApproachRocket_SeedGlide(Word self) { return callVia<s32>(k3_007B3EA0, 0x7B3EA0, self); }
inline s32 LandStateObserverVector_Reserve(Word self, Word a1) { return call<s32>(0x7B4400, self, {a1}); }
inline s32 LandStateObserverVector_Resize(Word self, Word a1) { return callVia<s32>(k3_007B4500, 0x7B4500, self, {a1}); }
inline float RocketClass_IgnitionLift(Word self) { return callFloatVia(k3_00809DE0, 0x809DE0, self); }
inline float Rocket_FlightTimeToRange(Word self, Word a1) { return callFloatVia(k3_00809E10, 0x809E10, self, {a1}); }
}
}
