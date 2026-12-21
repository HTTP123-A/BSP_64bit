#pragma once
#include "../auto/auto_support.h"

namespace game::net_replication_build_sync_delta {
#pragma pack(push, 1)
struct EntityPose;
struct Object_2;
struct Math;
struct Object_4;
struct Vector3;
struct Object_6;
struct PlayerRecord;
struct Object_8;
struct Object_9;
struct Object_10;

struct EntityPose {
    u8 unknown_0[0x2EC];
    u8 unknown_2EC[0x4];                     // the quick sync step: units::RoleState::quickSyncUntil (own/ships/role_state.h)
};
static_assert(sizeof(EntityPose) == 0x2F0);
struct Object_2 {
    Ref<PlayerRecord> playerRecord_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector3) == 0x18);
struct Object_6 {
    float field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct PlayerRecord {
    u8 unknown_0[0x50];
    s32 field_50;
    u8 unknown_54[0x58];
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    u8 field_C8;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(PlayerRecord) == 0xCC);
struct Object_8 {
    u8 unknown_0[0x2078];
    Ref<Object_9> field_2078;
    Ref<Object_9> field_207C;
};
static_assert(sizeof(Object_8) == 0x2080);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[15839568];
    u8 field_F1B150;
    u8 unknown_F1B151[0x3];
};
static_assert(sizeof(Object_10) == 15839572);
#pragma pack(pop)
}
