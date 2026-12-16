#pragma once
#include "hbd1570_types.h"

namespace game::hbd1570 {
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kTable_GameAllocator = game::exe::var::rdata::rdata_D68204;   // table of functions
namespace exe {
inline s32 GameAllocator_InitBins(Word self) { return call<s32>(game::exe::fn::app::BSP_GameAllocator_InitBins, self); }
}
}
