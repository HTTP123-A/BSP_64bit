#pragma once
#include "ha78ec0_types.h"

namespace game::ha78ec0 {

namespace exe {
inline DialogChannelRecord* DialogChannelRecord_Construct(Word self) { return call<DialogChannelRecord*>(0xA77F80, self); }
inline void DialogChannelRecords_Reserve(Word self, Word a1) { call(0xA78DC0, self, {a1}); }
}
}
