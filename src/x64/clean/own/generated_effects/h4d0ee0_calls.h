#pragma once
#include "h4d0ee0_types.h"

namespace game::h4d0ee0 {

namespace exe {
inline void EffectHandleVector_PushBack(Word self, Word a1) { call(0x4CAF50, self, {a1}); }
inline void EffectHandleVector_Resize(Word self, Word a1) { call(0x4CB160, self, {a1}); }
inline s32 EffectHandle_AcquireByName(Word result, Word name, Word a1) { return callRegisters<s32>(0x871BA0, result, name, {a1}); }
}
}
