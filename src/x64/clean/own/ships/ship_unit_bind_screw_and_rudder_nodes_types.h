#pragma once
#include "../auto/auto_support.h"

namespace game::ships_ship_unit_bind_screw_and_rudder_nodes {
#pragma pack(push, 1)
struct Model {
    u8 unknown_0[0x160];
    u32 nodes;
};
static_assert(sizeof(Model) == 0x164);
struct ShipUnit {
    u8 unknown_0[0x360];
    Ref<Model> model;
    u8 unknown_364[0xD08];
    u32 screws[4];
    u32 rudders[3];
    float screwAngles[4];
    float rudderAngle;
};
static_assert(sizeof(ShipUnit) == 0x109C);
struct RadarEntry {                                                       // of our mod: the radar dishes of a ship that turn
    Ref<ShipUnit> ship;
    u32 model;
    u32 dish1;
    u32 dish2;
    float angle1;
    float angle2;
    u32 dish3;
    float angle3;
};
static_assert(sizeof(RadarEntry) == 0x20);
#pragma pack(pop)
}
