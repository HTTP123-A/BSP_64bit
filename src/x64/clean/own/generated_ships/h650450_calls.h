#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h650450_types.h"

namespace game::h650450 {
inline float& g_E08CB0 = global<float>(0xE08CB0);
inline Ref<EntityPose>& g_E188D8 = global<Ref<EntityPose>>(0xE188D8);
inline float& g_E19824 = global<float>(0xE19824);
inline u8& g_E19828 = global<u8>(0xE19828);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 HudSubmarineScreen_PulseAlpha(Word self) { return callVia<s32>(k3_006501A0, 0x6501A0, self); }
}
}
