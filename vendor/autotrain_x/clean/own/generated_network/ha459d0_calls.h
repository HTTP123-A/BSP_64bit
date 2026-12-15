#pragma once
#include "ha459d0_types.h"

namespace game::ha459d0 {

namespace exe {
inline s32 XLiveStatRecord_Assign(Word self, Word a1) { return call<s32>(0x992F60, self, {a1}); }
inline s32 XLiveStatRecord_MoveRangeUp(Word a1, Word a2, Word a3) { return call<s32>(0x9930A0, 0, {a1, a2, a3}); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x9934D0, self, {a1}); }
}
}
