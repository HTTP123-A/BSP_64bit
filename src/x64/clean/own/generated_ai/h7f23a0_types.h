#pragma once
#include "../auto/auto_support.h"

namespace game::h7f23a0 {
#pragma pack(push, 1)
struct Matrix;
struct EntityPose;
struct Shape;
struct PlaneSquadron;
struct Station;
struct GameTuning;
struct Matrix {
    float rows[3][4];
    Vec3 place;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_10C[0xB64];
    float pitch;
};
static_assert(sizeof(EntityPose) == 0xC74);
struct Shape {
    u8 unknown_0[0xA4];
    float field_A4;
};
static_assert(sizeof(Shape) == 0xA8);
struct PlaneSquadron {
    u8 unknown_0[0x35C];
    Ref<Shape> shape;
    u8 unknown_360[0x70];
    Ref<EntityPose> carrier;
    u8 unknown_3D4[0x10];
    s32 formation;
    float tightness;
};
static_assert(sizeof(PlaneSquadron) == 0x3EC);
struct Station {
    Vec3 place;
    float heading;
    float pitch;
};
static_assert(sizeof(Station) == 0x14);
struct GameTuning {
    u8 unknown_0[0x3D0];
    Vec3 spacing;
    Vec3 spacingLevel;
    u8 field_3E8;
    u8 field_3E9;
    u8 unknown_3EA[0x2];
};
static_assert(sizeof(GameTuning) == 0x3EC);
#pragma pack(pop)
}
