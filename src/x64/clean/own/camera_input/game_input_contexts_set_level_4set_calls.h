#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_input_contexts_set_level_4set_types.h"

namespace game::camera_input_game_input_contexts_set_level_4set {

namespace exe {
inline void free(Word a1) { call(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline void GameInputContexts_ApplyLevels(Word self, Word a1) { callVia<u32>(k3_004C4300, game::exe::fn::camera::BSP_GameInputContexts_ApplyLevels, self, {a1}); }
inline void Vector_Assign(Word self, Word other) { callVia<u32>(k3_004D3740, game::exe::fn::byteList::assign, self, {other}); }
inline void Vector_PushBack(Word self, Word value) { callVia<u32>(k3_004D6840, game::exe::fn::other::fn_4D6840, self, {value}); }
}
}
