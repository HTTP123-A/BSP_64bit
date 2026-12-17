#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_state_follow_exit_types.h"

namespace game::ai_bot_state_follow_exit {

namespace exe {
inline s32 Plane_ClearTurboByte(Word self) { return callVia<s32>(k3_007B8A90, game::exe::fn::planes::BSP_Plane_ClearTurboByte, self); }
}
}
