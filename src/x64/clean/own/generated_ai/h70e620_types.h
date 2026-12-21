#pragma once
#include "../auto/auto_support.h"

namespace game::h70e620 {
#pragma pack(push, 1)
struct Object_2;
struct UnitGroup;
struct Object_4;
struct Observer;

struct Object_2 {
    Ref<Observer> observer_0;
    u32 field_4[3];
    float distX[4];
    float distZ[4];
    u32 field_30;
};
static_assert(sizeof(Object_2) == 0x34);
struct UnitGroup {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    Object_2 items_18[24];
    s32 memberCount;
    u32 field_4FC;
    u32 field_500;
    u32 field_504;
};
static_assert(sizeof(UnitGroup) == 0x508);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Observer {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Observer) == 0x288);
#pragma pack(pop)
}
