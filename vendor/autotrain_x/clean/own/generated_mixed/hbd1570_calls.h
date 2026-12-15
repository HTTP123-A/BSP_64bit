#pragma once
#include "hbd1570_types.h"

namespace game::hbd1570 {
constexpr u32 kImport_InitializeCriticalSection = 0xCE220C;   // import
constexpr u32 kTable_GameAllocator = 0xD68204;   // table of functions
namespace exe {
inline s32 GameAllocator_InitBins(Word self) { return call<s32>(0xBD1000, self); }
}
}
