#pragma once
#include "../auto/auto_support.h"

namespace game::haf1450 {
#pragma pack(push, 1)
struct Device;
struct Buffer;
struct Material;
struct Texture {
    s32 vtable;
    s32 references;
};
struct VertexFormats {                                                    // the formats of up to four vertex streams
    s32 formats[4];
    s32 count;
};
struct ParticleShaderSet {
    s32 vtable;
    Ref<Buffer> indices;
    Ref<Material> axialN0S0;
    Ref<Material> axialN0S1;
    Ref<Material> axialN1S0;
    Ref<Material> axialN1S1;
    Ref<Material> axialDistance;
    s32 axialFormat;
    s32 axialLayout;
    Ref<Material> floating;
    s32 floatingFormat;
    s32 floatingLayout;
};
#pragma pack(pop)
}
