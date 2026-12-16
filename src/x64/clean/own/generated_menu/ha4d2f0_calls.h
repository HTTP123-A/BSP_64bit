#pragma once
#include "ha4d2f0_types.h"

namespace game::ha4d2f0 {
constexpr u32 kTable_MovieTextureBase = game::exe::var::rdata::rdata_D24ED8;   // table of functions
namespace exe {
inline s32 MovieDecoder_DestructState(Word self) { return call<s32>(game::exe::fn::other::BSP_MovieDecoder_DestructState, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
