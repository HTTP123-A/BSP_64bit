// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hadf960_calls.h"

namespace game::hadf960 {
namespace {
// ADF960
void TerrainTile_CreateFloatBlock(TerrainTile* self, s32 node) {
    auto* block = as<TerrainFloatBlock>(allocate(56u));
    if (block) block = exe::TerrainFloatBlock_Construct(block, 33, 33);
    callVirtual(block, 4 /* Read */, {node});
    exe::TerrainTile_SetBlock(self, block);
    letGo(block);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_TerrainTile_CreateFloatBlock), "auto_scene", "TerrainTile_CreateFloatBlock", GAME_MEMBER(TerrainTile_CreateFloatBlock)},
};
const bool installed = install(rows);
}  // namespace
}
