#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha39550_types.h"

namespace game::ha39550 {
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D23BA4;   // table of functions
namespace exe {
inline s32 cNetworkConsole_CloseSockets(Word self) { return callVia<s32>(k3_00A39500, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets, self); }
}
}
