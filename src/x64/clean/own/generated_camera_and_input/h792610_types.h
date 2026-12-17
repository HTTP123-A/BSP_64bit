#pragma once
#include "../auto/auto_containers.h"

namespace game::h792610 {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x3];
    Matrix world;
};
struct CameraKey {
    float unknown_0;
    float rho;
};
struct CameraTarget {
    u8 unknown_0[0x14];
    Ref<Entity> entity;
};
static_assert(sizeof(CameraTarget) == 24);
struct GameCamera {
    u8 unknown_0[0x1C];
    Ref<Entity> entity;
};
struct GameCameraModifier {
    u8 unknown_0[0x4];
    Ref<GameCamera> camera;
    u8 unknown_8[0x20];
    Vector<CameraKey> keys;
    u8 unknown_38[0x30];
    Vector<CameraTarget> targets;
};
#pragma pack(pop)
}
