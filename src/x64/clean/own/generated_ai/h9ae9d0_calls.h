#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9ae9d0_types.h"

namespace game::h9ae9d0 {

namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase(Word self) { return call<s32>(0x99B660, self); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, 0x99B740, self); }
inline s32 BotApproachDropKamikaze_Update(Word self, Word a1) { return call<s32>(0x9ADE00, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_4* GameTuning_GetSingleton(Word self) { return call<Object_4*>(0x42E740, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
