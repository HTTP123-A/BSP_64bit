#pragma once
#include "h5f1a90_types.h"

namespace game::h5f1a90 {

namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
