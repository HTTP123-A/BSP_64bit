#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4d8c00_types.h"

namespace game::h4d8c00 {

namespace exe {
inline void free(Word a1) { call(0xBF65AC, 0, {a1}); }
inline void GameInputContexts_ApplyLevels(Word self, Word a1) { callVia<u32>(k3_004C4300, 0x4C4300, self, {a1}); }
inline void Vector_Assign(Word self, Word other) { callVia<u32>(k3_004D3740, 0x4D3740, self, {other}); }
inline void Vector_PushBack(Word self, Word value) { call(0x4D6840, self, {value}); }
}
}
