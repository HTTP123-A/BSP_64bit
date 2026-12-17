#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbd1570_types.h"

namespace game::hbd1570 {
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kTable_GameAllocator = game::exe::var::rdata::rdata_D68204;   // table of functions
namespace exe {
inline s32 GameAllocator_InitBins(Word self) { return callVia<s32>(k3_00BD1000, game::exe::fn::app::BSP_GameAllocator_InitBins, self); }
}
}
