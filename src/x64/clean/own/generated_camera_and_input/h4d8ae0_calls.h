#pragma once
#include "h4d8ae0_types.h"

namespace game::h4d8ae0 {

namespace exe {
inline void free(Word a1) { call(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline void GameInputContexts_SetLevelSet(Word self, Word a1, Word a2) { call(game::exe::fn::gui::setMenuInput, self, {a1, a2}); }
inline void Vector_PushBack(Word self, Word value) { call(game::exe::fn::other::fn_4D6840, self, {value}); }
}
}
