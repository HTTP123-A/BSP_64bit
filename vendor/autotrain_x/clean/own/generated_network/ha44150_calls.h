#pragma once
#include "ha44150_types.h"

namespace game::ha44150 {

namespace exe {
inline void XLiveVoice_SetMuteAllAndReapply(Word self, Word a1, Word a2) { call<void>(0xA49180, self, {a1, a2}); }
}
}
