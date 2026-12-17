#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "x_live_system_startup_types.h"

namespace game::net_x_live_system_startup {

namespace exe {
inline s32 XLiveSystem_ClearFriendsList(Word self) { return callVia<s32>(k3_00A43FA0, game::exe::fn::network::BSP_XLiveSystem_ClearFriendsList, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
