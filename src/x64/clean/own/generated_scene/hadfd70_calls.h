#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hadfd70_types.h"

namespace game::hadfd70 {
constexpr u32 kTable_TerrainVisibilityGroup = game::exe::var::rdata::rdata_D5D314;   // table of functions
namespace exe {
inline void TerrainU16Block_Construct(Word self, Word a1, Word a2) { callVia<u32>(k3_00ADC420, game::exe::fn::ocean::BSP_TerrainU16Block_Construct, self, {a1, a2}); }
inline s32 TerrainTile_SetBlock(Word self, Word a1) { return callVia<s32>(k3_00ADF8B0, game::exe::fn::ocean::BSP_TerrainTile_SetBlock, self, {a1}); }
}
}
