#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4d0ee0_types.h"

namespace game::h4d0ee0 {

namespace exe {
inline void EffectHandleVector_PushBack(Word self, Word a1) { callVia<u32>(k3_004CAF50, 0x4CAF50, self, {a1}); }
inline void EffectHandleVector_Resize(Word self, Word a1) { callVia<u32>(k3_004CB160, 0x4CB160, self, {a1}); }
inline s32 EffectHandle_AcquireByName(Word result, Word name, Word a1) { return callRegistersVia<s32>(k3_00871BA0, 0x871BA0, result, name, {a1}); }
}
}
