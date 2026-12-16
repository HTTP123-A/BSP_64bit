#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h76b760_types.h"

namespace game::h76b760 {
constexpr u32 kTable_SessionMessage04 = game::exe::var::rdata::rdata_D03048;   // table of functions
namespace exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
}
}
