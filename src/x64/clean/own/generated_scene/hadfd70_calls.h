#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hadfd70_types.h"

namespace game::hadfd70 {
constexpr u32 kTable_TerrainVisibilityGroup = 0xD5D314;   // table of functions
namespace exe {
inline void TerrainU16Block_Construct(Word self, Word a1, Word a2) { callVia<u32>(k3_00ADC420, 0xADC420, self, {a1, a2}); }
inline s32 TerrainTile_SetBlock(Word self, Word a1) { return call<s32>(0xADF8B0, self, {a1}); }
}
}
