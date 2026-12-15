#pragma once
#include "h4d6f30_types.h"

namespace game::h4d6f30 {

namespace exe {
inline s32 function_4CEA30(Word self, Word a1) { return call<s32>(0x4CEA30, self, {a1}); }
inline Object_4* function_4D0E10(Word a1, Word a2, Word a3) { return call<Object_4*>(0x4D0E10, 0, {a1, a2, a3}); }
}
}
