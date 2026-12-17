#pragma once
#include "../auto/auto_support.h"

namespace game::ships_landing_troop_kill_all_member_entities {
#pragma pack(push, 1)
struct LandingTroop;
struct MemberNode;
struct Object_4;
struct Object_5;
struct MissionEntity;

struct MemberNode {
    Ref<MemberNode> next;
    u8 unknown_4[0x4];
    Ref<Object_5> field_8;
    Ref<MissionEntity> missionEntity_C;
    u8 unknown_10[0x8];
    Ref<Object_4> field_18;
};
static_assert(sizeof(MemberNode) == 0x1C);
struct MemberList { u32 allocator; Ref<MemberNode> head; s32 count; };
struct LandingTroop {
    u8 unknown_0[0xB4];
    MemberList members[3];
    Ref<s32> field_D8;
};
static_assert(sizeof(LandingTroop) == 0xDC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x38];
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_5) == 0x3C);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
#pragma pack(pop)
}
