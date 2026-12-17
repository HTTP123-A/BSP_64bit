#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9ca4a0_types.h"

namespace game::h9ca4a0 {
constexpr u32 kTable_BotApproachStrafe = game::exe::var::rdata::rdata_D20FC8;   // table of functions
namespace exe {
inline s32 BotApproachStrafe_SeedGlide(Word self) { return callVia<s32>(k3_009CA3B0, game::exe::fn::other::BSP_BotApproachStrafe_SeedGlide, self); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return callVia<s32>(k3_009FB200, game::exe::fn::ai::BSP_BotApproachTargetRef_Construct, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_4* GameTuning_GetSingleton(Word self) { return callVia<Object_4*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Unit_MinKind21ComponentSpeed(Word self) { return callFloatVia(k3_007C2610, game::exe::fn::other::BSP_Unit_MinKind21ComponentSpeed, self); }
}
}
