#pragma once
#include "ha4d2f0_types.h"

namespace game::ha4d2f0 {
constexpr u32 kTable_MovieTextureBase = 0xD24ED8;   // table of functions
namespace exe {
inline s32 MovieDecoder_DestructState(Word self) { return call<s32>(0xA4CF30, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
