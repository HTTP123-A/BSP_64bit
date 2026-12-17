#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_a39550_types.h"

namespace game::net_function_a39550 {
namespace exe {
inline s32 cNetworkConsole_CloseSockets(Word self) { return callVia<s32>(k3_00A39500, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets, self); }
}
}
