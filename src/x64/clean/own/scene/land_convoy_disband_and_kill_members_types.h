#pragma once
#include "../auto/auto_support.h"

namespace game::scene_land_convoy_disband_and_kill_members {
#pragma pack(push, 1)
struct Object_2;
struct LandConvoy;
struct Object_3;
struct MissionEntity;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct LandConvoy {
    u8 unknown_0[0x70];
    s32 field_70;
    u8 unknown_74[0x320];
    Object_2 field_394;
};
static_assert(sizeof(LandConvoy) == 0x3A0);
struct Object_3 {
    Ref<MissionEntity> missionEntity_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MissionEntity {
    u8 unknown_0[0x738];
    s32 field_738;
};
static_assert(sizeof(MissionEntity) == 0x73C);
#pragma pack(pop)
}
