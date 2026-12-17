#pragma once
#include "../auto/auto_support.h"

namespace game::render_nose_art_load_textures {
#pragma pack(push, 1)
struct Device;
struct Texture {
    u8 unknown_0[0x4];
    s32 references;
};
struct NoseArt {
    u8 unknown_0[0x104];
    Ref<Texture> textures[3];
};
#pragma pack(pop)
}
