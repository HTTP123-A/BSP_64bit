#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4d0ea0_types.h"

namespace game::h4d0ea0 {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CE7514;   // table of functions
namespace exe {
inline s32 EnumTable_ClearCEnums(Word self) { return callVia<s32>(k3_004D0760, game::exe::fn::other::BSP_EnumTable_ClearCEnums, self); }
}
}
