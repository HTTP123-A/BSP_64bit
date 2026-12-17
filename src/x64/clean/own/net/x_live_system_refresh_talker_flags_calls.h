#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "x_live_system_refresh_talker_flags_types.h"

namespace game::net_x_live_system_refresh_talker_flags {

namespace exe {
inline void XLiveVoice_SetMuteAllAndReapply(Word self, Word a1, Word a2) { callVia<void>(k3_00A49180, game::exe::fn::sound::BSP_XLiveVoice_SetMuteAllAndReapply, self, {a1, a2}); }
}
}
