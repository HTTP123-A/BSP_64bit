#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9ca4a0_types.h"

namespace game::h9ca4a0 {
constexpr u32 kTable_BotApproachStrafe = 0xD20FC8;   // table of functions
namespace exe {
inline s32 BotApproachStrafe_SeedGlide(Word self) { return callVia<s32>(k3_009CA3B0, 0x9CA3B0, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return call<s32>(0x9FB200, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_4* GameTuning_GetSingleton(Word self) { return call<Object_4*>(0x42E740, self); }
inline float Unit_MinKind21ComponentSpeed(Word self) { return callFloat(0x7C2610, self); }
}
}
