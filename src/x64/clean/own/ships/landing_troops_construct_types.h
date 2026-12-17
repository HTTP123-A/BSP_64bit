#pragma once
#include "../auto/auto_containers.h"

namespace game::ships_landing_troops_construct {
#pragma pack(push, 1)
struct LuaObject {
    s32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
struct Matrix {
    float words[16];
};
static_assert(sizeof(Matrix) == 0x40);
struct PoseNode {
    u8 unknown_0[0x3C];
    Ref<PoseNode> parent;
    u8 unknown_40[0x34];
    Matrix local;
    u8 unknown_B4[0x14];
    bool worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(PoseNode) == 0x110);
struct Entity {
    u8 unknown_0[0x3C];
    Ref<PoseNode> pose;
};
static_assert(sizeof(Entity) == 0x40);
struct ScenePath {
    u8 unknown_0[0x8];
    Ref<Ref<Vec3>> firstPoint;
    Ref<Ref<Vec3>> lastPoint;
    s32 pointCount() const { return firstPoint ? s32(lastPoint.address - firstPoint.address) >> 2 : 0; }
};
static_assert(sizeof(ScenePath) == 0x10);
struct PathObject {
    u8 unknown_0[0x1E4];
    ScenePath path;
};
static_assert(sizeof(PathObject) == 0x1F4);
struct TroopType {                                                        // what one kind of passenger looks like
    u32 table;
    u8 unknown_4[0x34];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(TroopType) == 0x3C);
struct SoldierType {
    u8 unknown_0[0x7C];
};
static_assert(sizeof(SoldierType) == 0x7C);
struct PointerArray {
    Ref<u32> items;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(PointerArray) == 0xC);
struct ShipClass {
    u8 unknown_0[0x814];
    s32 landingTroopClass;
};
static_assert(sizeof(ShipClass) == 0x818);
struct Ship {
    u8 unknown_0[0x538];
    Ref<ShipClass> shipClass;
};
static_assert(sizeof(Ship) == 0x53C);
struct Game {
    u8 unknown_0[0x1A0C];
    u8 lua[4];
};
static_assert(sizeof(Game) == 0x1A10);
struct LandingTroops {
    u32 table;
    u8 unknown_4[0x1C];
    u8 field_20;
    u8 unknown_21[0x3];
    float speed;
    float maxDeflection;
    float distance;
    float runMinTime;
    float runMaxTime;
    float fireMinTime;
    float fireMaxTime;
    float dieChance;
    s32 troopClass;
    PointerArray types;
    Ref<PoseNode> ground;                                                 // the paths are fixed to it
    Matrix groundWorld;
    float margin;
    Box bounds;                                                           // around all paths
    u8 lists[3][12];
    Ref<Ref<PathObject>> paths;                                           // four places, the first one is always used
    Ref<Ship> ship;
    u32 field_E0;
};
static_assert(sizeof(LandingTroops) == 0xE4);
#pragma pack(pop)
}
