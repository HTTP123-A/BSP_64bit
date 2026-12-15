#pragma once
#include "../auto/auto_support.h"

namespace game::hb8b980 {
#pragma pack(push, 1)
struct FlareVertex {
    Vec3 position;
    float w;
    u32 color;
    u32 unknown_14;
    float u, v;
    u32 unknown_20[2];
};
static_assert(sizeof(FlareVertex) == 40);
struct Buffer;
struct Geometry {
    u8 unknown_0[0x60];
    Ref<Buffer> indices;
};
struct Size {
    float x, y;
};
#pragma pack(pop)
}
