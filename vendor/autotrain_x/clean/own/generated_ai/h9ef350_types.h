#pragma once
#include "../auto/auto_support.h"

namespace game::h9ef350 {
#pragma pack(push, 1)
struct Vec2;
struct TargetUnit;
struct Neighbour;
struct WeaponDirector;
struct GameSettings;
struct UnitInstance;
struct ShipAi;
struct Vec2 {
    float x, z;
};
static_assert(sizeof(Vec2) == 0x8);
struct TargetUnit {
    u8 unknown_0[0x54];
    s32 side;
    u8 unknown_58[0x6];
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(TargetUnit) == 0x60);
struct Neighbour {
    u8 unknown_0[0x14];
    Ref<TargetUnit> unit;
    u8 unknown_18[0x51];
    u8 field_69;
    u8 unknown_6A[0x2];
    float distanceSquared;
    float bearing;
    u8 field_74;
    u8 field_75;
    u8 unknown_76[0x12];
    s32 passSide;
};
static_assert(sizeof(Neighbour) == 0x8C);
struct WeaponDirector {
    u8 unknown_0[0x241];
    u8 field_241;
    u8 unknown_242[0x2];
};
static_assert(sizeof(WeaponDirector) == 0x244);
struct GameSettings {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(GameSettings) == 0x8);
struct UnitInstance {
    u32 vtable;
};
static_assert(sizeof(UnitInstance) == 0x4);
struct ShipAi {
    u8 unknown_0[0x184];
    Vec2 field_184;
    u8 unknown_18C[0x20];
    Vec2 direction;
    u8 unknown_1B4[0x170];
    float heading;
    u8 unknown_328[0x14];
    float distance;
    u8 unknown_340[0x14];
    float field_354;
    u8 unknown_358[0x4];
    s32 field_35C;
    u8 unknown_360[0x90];
    s32 field_3F0;
    u8 unknown_3F4[0x8];
    Ref<UnitInstance> unit;
    u8 unknown_400[0x204];
    s32 neighbourCount;
    Ref<Neighbour> neighbours[1];
};
static_assert(sizeof(ShipAi) == 0x60C);
#pragma pack(pop)
}
