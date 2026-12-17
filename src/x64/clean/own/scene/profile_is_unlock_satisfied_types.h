#pragma once
#include "../auto/auto_support.h"

namespace game::scene_profile_is_unlock_satisfied {
#pragma pack(push, 1)
struct SetPlace {
    u32 set;
    u32 node;
};
struct NameSet {
    u32 field_0;
    u32 end;
    s32 count;
};
struct MissionProgress {
    u8 unknown_0[0x4];
};
struct Profile {
    u8 unknown_0[0x64];
    Ref<MissionProgress> missionProgress_64;
    u8 unknown_68[0x8];
    NameSet names_70;
    NameSet names_7C;
};
#pragma pack(pop)
}
