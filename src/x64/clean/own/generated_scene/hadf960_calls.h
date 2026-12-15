#pragma once
#include "hadf960_types.h"

namespace game::hadf960 {

namespace exe {
inline s32 TerrainTile_SetBlock(Word self, Word a1) { return call<s32>(0xADF8B0, self, {a1}); }
inline TerrainFloatBlock* TerrainFloatBlock_Construct(Word self, Word a1, Word a2) { return call<TerrainFloatBlock*>(0xAEDAC0, self, {a1, a2}); }
}
}
