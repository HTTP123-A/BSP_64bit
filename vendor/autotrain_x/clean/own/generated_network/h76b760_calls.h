#pragma once
#include "h76b760_types.h"

namespace game::h76b760 {
constexpr u32 kTable_SessionMessage04 = 0xD03048;   // table of functions
namespace exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return call<s32>(0x75B430, self, {a1}); }
}
}
