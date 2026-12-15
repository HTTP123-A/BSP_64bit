#pragma once
#include "h848fb0_types.h"

namespace game::h848fb0 {

namespace exe {
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x848A10, self, {a1, a2, a3, a4}); }
}
}
