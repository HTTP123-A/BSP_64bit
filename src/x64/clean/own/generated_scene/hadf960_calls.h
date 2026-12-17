#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hadf960_types.h"

namespace game::hadf960 {

namespace exe {
inline s32 TerrainTile_SetBlock(Word self, Word a1) { return callVia<s32>(k3_00ADF8B0, game::exe::fn::ocean::BSP_TerrainTile_SetBlock, self, {a1}); }
inline TerrainFloatBlock* TerrainFloatBlock_Construct(Word self, Word a1, Word a2) { return callVia<TerrainFloatBlock*>(k3_00AEDAC0, game::exe::fn::ocean::BSP_TerrainFloatBlock_Construct, self, {a1, a2}); }
}
}
