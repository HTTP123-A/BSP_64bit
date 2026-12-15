// xocean834cc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xocean834cc0e {
#pragma pack(push, 1)
struct UnitInstance;
struct Object_2;
struct Vector3f;
struct PointEffect;
struct Object_5;
struct GameWorld;
struct Projectile;
struct Object_9;
struct Object_8;
struct Vector3;
struct TorpedoProjectile;
struct Direction;
struct EntityPose;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct WaterMine;
struct BSP;
struct CG;
struct BombProjectile;

struct UnitInstance {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x468];
    Ref<Object_5> field_538;
    u8 unknown_53C[0x4B0];
    Ref<PointEffect> pointEffect_9EC;
    u8 unknown_9F0[0xC];
    float field_9FC;
};
static_assert(sizeof(UnitInstance) == 0xA00);
struct Object_2 {
    double field_0;
};
static_assert(sizeof(Object_2) == 0x8);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector3f) == 0x18);
struct PointEffect {
    float field_0;
    u8 unknown_4[0x4C];
    float field_50;
    float field_54;
};
static_assert(sizeof(PointEffect) == 0x58);
struct Object_5 {
    u8 unknown_0[0x500];
    float field_500;
};
static_assert(sizeof(Object_5) == 0x504);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
struct Projectile {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Projectile) == 0x10);
struct Object_9 {
    s32 field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x14];
    Object_9 field_14;
    u8 unknown_30[0x90];
    s32 field_C0;
};
static_assert(sizeof(Object_8) == 0xC4);
struct Vector3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3) == 0x4);
struct TorpedoProjectile {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    Vector3 field_8;
    float field_C;
    u8 unknown_10[0x34];
    u8 field_44;
    u8 unknown_45[0x1B];
    float field_60;
    float field_64;
    s32 field_68;
    u8 unknown_6C[0xF0];
    float field_15C;
    u8 unknown_160[0xC];
    float field_16C;
};
static_assert(sizeof(TorpedoProjectile) == 0x170);
struct Direction {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Direction) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x23];
    Direction field_EC;
    u8 unknown_F0[0xC];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(EntityPose) == 0x110);
struct Object_14 {
    u32 table;
    float field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x24];
    s32 field_24;
    u8 unknown_28[0xB0];
    s32 field_D8;
    float field_DC;
    u8 unknown_E0[0xC];
    float field_EC;
};
static_assert(sizeof(Object_15) == 0xF0);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x19E4];
    s32 field_19EC;
    Ref<GameWorld> gameWorld_19F0;
    u8 unknown_19F4[0x5F0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_16) == 0x1FE8);
struct Object_17 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_17) == 0xC);
struct WaterMine {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0xD0];
    s32 field_3E4;
    u8 unknown_3E8[0x80];
    s32 field_468;
    u8 field_46C;
    u8 unknown_46D[0x3];
};
static_assert(sizeof(WaterMine) == 0x470);
struct BSP {
    u8 unknown_0[0x46C];
    u8 field_46C;
    u8 unknown_46D[0x3];
};
static_assert(sizeof(BSP) == 0x470);
struct CG {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CG) == 0x4);
struct BombProjectile {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0xD0];
    s32 field_3E4;
};
static_assert(sizeof(BombProjectile) == 0x3E8);
#pragma pack(pop)
}
