#pragma once
#include "h5ef550_types.h"

namespace game::h5ef550 {
constexpr u32 kText_en_US = game::exe::var::text::en_US;   // "en-US"
namespace exe {
inline s32 function_A4D464(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(game::exe::fn::menu::fn_A4D464, 0, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
