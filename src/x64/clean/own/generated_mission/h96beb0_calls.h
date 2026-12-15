#pragma once
#include "h96beb0_types.h"

namespace game::h96beb0 {

namespace exe {
inline s32 TreeIterator_Next(Word self) { return call<s32>(0x9669E0, self); }
}
}
