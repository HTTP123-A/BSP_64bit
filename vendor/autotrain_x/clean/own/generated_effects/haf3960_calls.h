#pragma once
#include "haf3960_types.h"

namespace game::haf3960 {

namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
