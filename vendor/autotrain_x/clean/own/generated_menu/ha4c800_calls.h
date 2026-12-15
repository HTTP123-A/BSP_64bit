#pragma once
#include "ha4c800_types.h"

namespace game::ha4c800 {

namespace exe {
inline bool MovieDecoder_Open(Word self, Word a1, Word a2, Word a3) { return call<bool>(0xA4CA40, self, {a1, a2, a3}); }
}
}
