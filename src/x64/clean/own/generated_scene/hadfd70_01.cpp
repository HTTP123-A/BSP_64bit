// by hand: fix_scene, 15.12.2026; the judge: weak
#include "hadfd70_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::ocean::BSP_TerrainTile_ReadU16Block), "auto_scene", "TerrainTile_ReadU16Block", GAME_MEMBER(TerrainTile_ReadU16Block)},
};
extern "C" const x32::Fn k3a_00ADFD70 = GAME_MEMBER(TerrainTile_ReadU16Block); extern "C" void k3_00ADFD70(x32::Cpu& c) { k3a_00ADFD70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
