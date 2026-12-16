#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7b41e0_types.h"

namespace game::h7b41e0 {
constexpr u32 kTable_BotApproachRocket = 0xD0577C;   // table of functions
namespace exe {
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return call<s32>(0x9FB200, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_5* GameTuning_GetSingleton(Word self) { return call<Object_5*>(0x42E740, self); }
inline s32 Target_RocketFireDistIndex(Word self) { return callVia<s32>(k3_007B3C00, 0x7B3C00, self); }
inline s32 BotApproachRocket_SeedGlide(Word self) { return callVia<s32>(k3_007B3EA0, 0x7B3EA0, self); }
}
}
