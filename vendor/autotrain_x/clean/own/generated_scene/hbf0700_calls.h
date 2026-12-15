#pragma once
#include "hbf0700_types.h"

namespace game::hbf0700 {

namespace exe {
inline s32 ResourceReaderBuffer_Reserve(Word self, Word a1) { return call<s32>(0xBF05D0, self, {a1}); }
}
}
