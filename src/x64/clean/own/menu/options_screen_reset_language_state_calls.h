#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "options_screen_reset_language_state_types.h"

namespace game::menu_options_screen_reset_language_state {
namespace exe {
inline s32 function_A4D464(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00A4D464, game::exe::fn::menu::fn_A4D464, 0, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
