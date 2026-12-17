#pragma once
#include "../auto/auto_support.h"

namespace game::render_directional_shadow_fit_cascade {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};
struct Camera {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    Matrix world;
    u8 unknown_130[0x48];
    float farPlane;
    u8 unknown_17C[0x48];
    float fieldOfView;
};
static_assert(offsetof(Camera, fieldOfView) == 0x1C4);
struct DirectionalShadow {
    u8 unknown_0[0x8];
    float farPlane;
    u8 unknown_C[0x14];
    Ref<Camera> lights[4];                                                 // one for each cascade
    Ref<Camera> eye;
    u8 unknown_34[0x4];
    Vec3 toSun;
    Matrix toShadow[4];
    Matrix toTexture[4];
    Matrix viewports[4];
    u8 unknown_344[0x5C];
    u8 isSunBehind[4];
    u8 unknown_3A4[0x8];
    Matrix toDepth[4];
    Vec4 depthColumns[4];
    float field_4EC;
};
static_assert(offsetof(DirectionalShadow, field_4EC) == 0x4EC);
#pragma pack(pop)
}
