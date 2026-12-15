#pragma once
#include "h5019d0_types.h"

namespace game::h5019d0 {

namespace exe {
inline s32 ReserveNativeLoadingWorkItems(Word self, Word a1) { return call<s32>(0x5018A0, self, {a1}); }
}
}
