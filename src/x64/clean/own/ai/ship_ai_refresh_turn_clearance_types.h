#pragma once
#include "../auto/auto_support.h"

namespace game::ai_ship_ai_refresh_turn_clearance {
#pragma pack(push, 1)
struct Vec2;
struct UnitController;
struct Occupant;
struct Unit;
struct Neighbour;
struct AvoidZone;
struct ShipAi;
struct WeaponDirector;
struct GameSettings;
struct Vec2 {
    float x, z;
};
static_assert(sizeof(Vec2) == 0x8);
struct UnitController {
    u32 vtable;
};
static_assert(sizeof(UnitController) == 0x4);
struct Occupant {
    u8 unknown_0[0x54];
    u32 kind;
};
static_assert(sizeof(Occupant) == 0x58);
struct Unit {
    u8 unknown_0[0x54];
    s32 side;
    u8 unknown_58[0x6];
    u8 field_5E;
    u8 unknown_5F[0x6D9];
    Ref<Occupant> occupant;
    u8 unknown_73C[0x8DC];
    Ref<UnitController> controller;
};
static_assert(sizeof(Unit) == 0x101C);
struct Neighbour {
    u8 unknown_0[0x14];
    Ref<Unit> unit;
};
static_assert(sizeof(Neighbour) == 0x18);
struct AvoidZone {
    s32 corners;
};
static_assert(sizeof(AvoidZone) == 0x4);
struct ShipAi {
    u8 unknown_0[0x18C];
    Vec2 bowLeft;
    Vec2 bowRight;
    u8 unknown_19C[0x10];
    Vec2 direction;
    float field_1B4;
    u8 unknown_1B8[0x16C];
    float heading;
    u8 unknown_328[0x8];
    float field_330;
    u8 unknown_334[0x20];
    float field_354;
    u8 unknown_358[0x4];
    s32 field_35C;
    u8 unknown_360[0x4];
    u8 field_364;
    u8 unknown_365[0xB];
    s32 state;
    float wait;
    u8 unknown_378[0x4];
    float clearance;
    u8 unknown_380[0x4C];
    float turnRadius;
    u8 unknown_3D0[0x24];
    u8 field_3F4;
    u8 unknown_3F5[0x7];
    Ref<Unit> unit;
    u8 unknown_400[0x204];
    s32 neighbourCount;
    Ref<Neighbour> neighbours[1];
    u8 unknown_60C[0x418];
    u32 searcher;
    u8 unknown_A28[0x14];
    AvoidZone avoidZone;
};
static_assert(sizeof(ShipAi) == 0xA40);
struct WeaponDirector {
    u8 unknown_0[0x242];
    u8 field_242;
    u8 unknown_243[0x1];
};
static_assert(sizeof(WeaponDirector) == 0x244);
struct GameSettings {
    u8 unknown_0[0x1D4];
    float field_1D4;
    u8 unknown_1D8[0x3C];
    float field_214;
    float field_218;
};
static_assert(sizeof(GameSettings) == 0x21C);
#pragma pack(pop)
}
