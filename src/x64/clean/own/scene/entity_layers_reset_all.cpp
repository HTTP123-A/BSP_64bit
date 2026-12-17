// by hand: fix_scene, 15.12.2026; the judge: proven
#include "entity_layers_reset_all_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_entity_layers_reset_all {
namespace {
// 4814C0
void SceneEntityLayers_ResetAll(SceneEntityLayers* self) {
    for (s32 layer = 0; layer < 4; ++layer) {
        const EntityLayer& entities = self->layers[layer];
        // the size is asked again every time: what is reset may remove itself
        for (u32 i = 0; entities.first && i < u32(entities.last.get() - entities.first.get()); ++i) exe::SceneEntityLayer_ResetChild(self, layer, i);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneEntityLayers_ResetAll), "scene_entity_layers_reset_all", "SceneEntityLayers_ResetAll", GAME_MEMBER(SceneEntityLayers_ResetAll)},
};
extern "C" const x32::Fn k3a_004814C0 = GAME_MEMBER(SceneEntityLayers_ResetAll); extern "C" void k3_004814C0(x32::Cpu& c) { k3a_004814C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
