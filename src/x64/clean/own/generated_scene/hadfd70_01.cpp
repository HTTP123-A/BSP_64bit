// by hand: fix_scene, 15.12.2026; the judge: weak
#include "hadfd70_calls.h"

namespace game::hadfd70 {
namespace {
// ADFD70
void TerrainTile_ReadU16Block(TerrainTile* self, s32 node) {
    auto* block = as<TerrainU16Block>(allocate(68u));
    if (block) {
        exe::TerrainU16Block_Construct(block, 33, 33);
        block->table = kTable_TerrainVisibilityGroup;
        block->field_C = 2;
    }
    callVirtual(block, 4 /* Read */, {node});
    exe::TerrainTile_SetBlock(self, block);
    letGo(block);
}

x32::Rep rows[] = {
    {0xADFD70, "auto_scene", "TerrainTile_ReadU16Block", GAME_MEMBER(TerrainTile_ReadU16Block)},
};
const bool installed = install(rows);
}  // namespace
}
