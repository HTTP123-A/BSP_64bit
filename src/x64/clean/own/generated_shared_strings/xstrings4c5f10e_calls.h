#pragma once
#include "../generated_shared_layouts/xlayout4c5f10e_calls.h"

namespace game::xlayout4c5f10e::exe {
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, game::exe::fn::menu::copyWide, self, {a1}); }
}
