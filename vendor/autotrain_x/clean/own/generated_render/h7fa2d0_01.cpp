// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h7fa2d0_calls.h"

namespace game::h7fa2d0 {
namespace {
// 7FA2D0
void NoseArt_LoadTextures(NoseArt* self) {
    for (s32 i = 0; i < 3; ++i) {
        Ref<Texture>& texture = self->textures[i];
        if (texture) {
            letGo(texture.get());
            texture.address = 0;
        }
        OwnedString path;
        exe::NoseArt_GetTexturePathRet(self, &path, i);
        if (path.length != 0) texture.address = callVirtual<u32>(g_F8D394.get(), 25, {&path, 0});
    }
}

x32::Rep rows[] = {
    {0x7FA2D0, "auto_render", "NoseArt_LoadTextures", GAME_MEMBER(NoseArt_LoadTextures)},
};
const bool installed = install(rows);
}  // namespace
}
