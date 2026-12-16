#pragma once
#include "ha39550_types.h"

namespace game::ha39550 {
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D23BA4;   // table of functions
namespace exe {
inline s32 cNetworkConsole_CloseSockets(Word self) { return call<s32>(game::exe::fn::network::BSP_cNetworkConsole_CloseSockets, self); }
}
}
