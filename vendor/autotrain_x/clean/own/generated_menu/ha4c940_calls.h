#pragma once
#include "ha4c940_types.h"

namespace game::ha4c940 {

namespace exe {
inline s32 MovieFileBase_ScalarDelete(Word self, Word a1) { return call<s32>(0xA4CA00, self, {a1}); }
}
}
