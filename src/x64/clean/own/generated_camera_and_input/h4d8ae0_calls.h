#pragma once
#include "h4d8ae0_types.h"

namespace game::h4d8ae0 {

namespace exe {
inline void free(Word a1) { call(0xBF65AC, 0, {a1}); }
inline void GameInputContexts_SetLevelSet(Word self, Word a1, Word a2) { call(0x4D6410, self, {a1, a2}); }
inline void Vector_PushBack(Word self, Word value) { call(0x4D6840, self, {value}); }
}
}
