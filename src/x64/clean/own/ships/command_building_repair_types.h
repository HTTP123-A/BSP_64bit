#pragma once
#include "../auto/auto_support.h"

namespace game::ships_command_building_repair {
#pragma pack(push, 1)
struct CommandBuilding;
struct UnitInstance;
struct Object_4;

struct CommandBuilding {
    u8 unknown_0[0x770];
    s32 field_770;
};
static_assert(sizeof(CommandBuilding) == 0x774);
struct UnitInstance {
    u8 unknown_0[0x44];
    Ref<UnitInstance> unitInstance_44;
    Ref<UnitInstance> unitInstance_48;
    u8 unknown_4C[0x11];
    u8 field_5D;
    u8 unknown_5E[0x30E];
    float field_36C;
    float field_370;
};
static_assert(sizeof(UnitInstance) == 0x374);
struct Object_4 {
    u8 unknown_0[0x2C];
    float items_2C[1];
    u8 unknown_30[0x10];
    float field_40;
};
static_assert(sizeof(Object_4) == 0x44);
#pragma pack(pop)
}
