#pragma once
#include "h990d80_types.h"

namespace game::h990d80 {

namespace exe {
inline u8 function_BF576A(Word a1, Word a2) { return call<u8>(0xBF576A, 0, {a1, a2}); }
}
}
