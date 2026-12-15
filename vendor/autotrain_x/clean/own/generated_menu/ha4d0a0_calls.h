#pragma once
#include "ha4d0a0_types.h"

namespace game::ha4d0a0 {

namespace exe {
inline s32 MovieTextureBase_ScalarDelete(Word self, Word a1) { return call<s32>(0xA4D2F0, self, {a1}); }
}
}
