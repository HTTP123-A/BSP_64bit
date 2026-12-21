#pragma once
#include "../auto/auto_support.h"

namespace game::h77fe80 {
#pragma pack(push, 1)
struct Session;
struct Object_3;
struct Object_2;
struct Object_4;
struct EntityHandleTable;
struct UnitGroup;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct WarningManager;

struct Session {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
};
static_assert(sizeof(Session) == 0x288);
struct Object_3 {
    s32 field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_2 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 unknown_18[0x8];
    Object_3 field_20;
    u8 unknown_24[0x4];
    Ref<Object_8> field_28;
    Ref<Object_9> field_2C;
};
static_assert(sizeof(Object_2) == 0x30);
struct Object_4 {
    u8 unknown_0[0x18CC];
    Ref<Object_10> items_18CC[1];
    u8 unknown_18D0[0x714];
    s32 field_1FE4;
};
static_assert(sizeof(Object_4) == 0x1FE8);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
struct UnitGroup {
    u8 unknown_0[0x4F8];
    s32 memberCount;
};
static_assert(sizeof(UnitGroup) == 0x4FC);
struct Object_7 {
    u8 unknown_0[0x10];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_10) == 0xC);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
