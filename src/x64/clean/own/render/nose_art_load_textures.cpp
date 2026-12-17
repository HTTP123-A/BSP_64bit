// by hand: fix_scene, 15.12.2026; the judge: proven
#include "nose_art_load_textures_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_nose_art_load_textures {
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
    {EXE_ROW(fn::render::BSP_NoseArt_LoadTextures), "render_nose_art_load_textures", "NoseArt_LoadTextures", GAME_MEMBER(NoseArt_LoadTextures)},
};
extern "C" const x32::Fn k3a_007FA2D0 = GAME_MEMBER(NoseArt_LoadTextures); extern "C" void k3_007FA2D0(x32::Cpu& c) { k3a_007FA2D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
