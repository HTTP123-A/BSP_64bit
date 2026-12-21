#pragma once
#include "../generated_shared_layouts/xlayout4bb8a0e_calls.h"

namespace game::xlayout4bb8a0e::exe {
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
}
