#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h946f00_types.h"

namespace game::h946f00 {
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
inline Ref<SpawnManager>& g_F89B3C = global<Ref<SpawnManager>>(0xF89B3C);
namespace exe {
inline s32 Unit_LossCountingSlot(Word self) { return callVia<s32>(k3_009FFD20, 0x9FFD20, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
inline float team_support_points_cap(Word self) { return callFloat(0x942130, self); }
inline float SpawnManager_SumRequestValue(Word self, Word a1) { return callFloatVia(k3_00946970, 0x946970, self, {a1}); }
}
}
