#pragma once
#include "../auto/auto_support.h"

namespace game::hb9ae00 {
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
struct Plane {
    Vec3 normal;
    float distance;
};
struct Camera {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    Matrix world;
    u8 unknown_130[0x94];
    float fieldOfView;
    float aspect;
    u8 unknown_1CC[0x8];
    float nearPlane;
    float farPlane;
};
struct OceanWaveField {
    u8 unknown_0[0xB8];
    float highestWave;
    u8 unknown_BC[0xB8];
    Matrix gridToWorld;
    Matrix worldToGrid;
    Matrix viewToGrid;
    u8 unknown_234[0x1E4];
    Matrix view;
    Matrix projection;
};
static_assert(offsetof(OceanWaveField, view) == 0x418 && offsetof(Camera, farPlane) == 0x1D8);
#pragma pack(pop)
}
