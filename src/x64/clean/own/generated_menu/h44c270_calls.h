#pragma once
#include "h44c270_types.h"

namespace game::h44c270 {
constexpr u32 kText_character = 0xCE49AC;   // "character"
constexpr u32 kText_name = 0xCE49B8;   // "name"
namespace exe {
inline s32 DialogCommand_WriteBase(Word self, Word a1) { return call<s32>(0x44C060, self, {a1}); }
}
}
