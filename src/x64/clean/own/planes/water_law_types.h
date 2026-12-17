#pragma once
#include "../auto/auto_support.h"

namespace game::planes_water {
#pragma pack(push, 1)
struct Matrix {
    float rows[12];
    Vec3 position;
    float last;
};
static_assert(sizeof(Matrix) == 0x40);
struct Plane {
    u32 table;
    u8 unknown_4[0xC4];
    u8 worldIsNew;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_10C[0xB58];
    float steerX;
    float steerY;
};
static_assert(sizeof(Plane) == 0xC6C);
struct PlaneClass {
    u8 unknown_0[0x180];
    float waterForce;
    float brakeDepth;
    u8 unknown_188[0xC];
    float floatHeight;
    float ignoreWings;
    u8 unknown_19C[0x68];
    float floatAngle;
    u8 unknown_208[0x300];
    float height;
};
static_assert(sizeof(PlaneClass) == 0x50C);
struct Game {
    u8 unknown_0[0x19F0];
    u32 water;
};
static_assert(sizeof(Game) == 0x19F4);
struct PlaneFlight {
    u32 table;
    u8 unknown_4;
    u8 unknown_5;
    u8 unknown_6[0x2];
    Ref<Plane> plane;
    Ref<PlaneClass> planeClass;
    u8 unknown_10[0x14];
    float turnX;
    float turnY;
    float turnZ;
    u8 unknown_30[0x14];
    float depth;
    u8 unknown_48[0x44];
    float unknown_8C;
    u8 unknown_90[0x4];
    u8 steersOnWater;
    u8 unknown_95[0x67];
    s32 law;
};
static_assert(sizeof(PlaneFlight) == 0x100);
#pragma pack(pop)
}
