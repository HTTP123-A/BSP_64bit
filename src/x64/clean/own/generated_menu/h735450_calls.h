#pragma once
#include "h735450_types.h"

namespace game::h735450 {
namespace exe {
inline s32 vsnprintf_l(Word a1, Word a2, Word a3, Word locale, Word list) { return call<s32>(game::exe::fn::other::fn_BFAB3D, 0, {a1, a2, a3, locale, list}); }
}
}
