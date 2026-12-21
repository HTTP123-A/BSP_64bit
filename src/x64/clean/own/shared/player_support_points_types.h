#pragma once
#include "../auto/auto_support.h"

namespace game::shared_player_support_points {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Unit;
struct SpawnManager;

struct Object_2 {
    u8 unknown_0[0x19CC];
    Ref<Object_3> field_19CC;
};
static_assert(sizeof(Object_2) == 0x19D0);
struct Object_3 {
    u8 unknown_0[0x58];
    Ref<Object_4> field_58;
};
static_assert(sizeof(Object_3) == 0x5C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Unit> unit_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Unit {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 gone;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x2A3];
    u8 movedCost[4];   // +304: units::RoleState::cost
    u8 unknown_308[0x6CC];
    Ref<Unit> squadron;
};
static_assert(sizeof(Unit) == 0x9D8);
struct SpawnManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpawnManager) == 0x4);
#pragma pack(pop)
}
