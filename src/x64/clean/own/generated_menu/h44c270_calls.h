#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h44c270_types.h"

namespace game::h44c270 {
constexpr u32 kText_character = game::exe::var::text::character;   // "character"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
namespace exe {
inline s32 DialogCommand_WriteBase(Word self, Word a1) { return callVia<s32>(k3_0044C060, game::exe::fn::other::BSP_DialogCommand_WriteBase, self, {a1}); }
}
}
