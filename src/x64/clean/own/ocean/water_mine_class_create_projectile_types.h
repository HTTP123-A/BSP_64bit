#pragma once
#include "../auto/auto_support.h"

namespace game::ocean_water_mine_class_create_projectile {
#pragma pack(push, 1)
struct Matrix {
    float m[4][4];
};
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> nextSibling;
};
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
};
struct WaterMineClass {
    u8 unknown_0[0x50];
    float speed;
};
struct ProjectileShot {
    s32 vtable;
    Ref<WaterMineClass> projectileClass;
    Vec3 velocity;
    u8 unknown_14[0x4C];
    Vec3 position;
    Vec3 positionBefore;
};
struct WaterMine {
    u8 unknown_0[0x48];
    Ref<SceneNode> firstChild;
    u8 unknown_4C[0x8];
    s32 field_54;
    u8 unknown_58[0x1C];
    Matrix local;
    u8 unknown_B4[0x14];
    u8 worldIsFresh;
    u8 unknown_C9[0x43];
    u8 hasInverse;
    u8 unknown_10D[0x203];
    ProjectileShot shot;
    u8 unknown_388[0xE8];
};
static_assert(sizeof(WaterMine) == 0x470);
#pragma pack(pop)
}
