// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h4814c0_calls.h"

namespace game::h4814c0 {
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
    {0x4814C0, "auto_scene", "SceneEntityLayers_ResetAll", GAME_MEMBER(SceneEntityLayers_ResetAll)},
};
const bool installed = install(rows);
}  // namespace
}
