#pragma once
#include "ha4c830_types.h"

namespace game::ha4c830 {

namespace exe {
inline s32 MovieDecoder_PrepareFrame(Word self) { return call<s32>(0xA4D140, self); }
}
}
