#pragma once
#include "../auto/auto_support.h"

namespace game::scene_world_replace_border_bounds {
#pragma pack(push, 1)
struct BorderZone {
    float width;
};
struct ListNode {
    Ref<ListNode> next;
    Ref<ListNode> before;
    Ref<BorderZone> zone;
};
struct ZoneList {
    u8 unknown_0[0x4];
    Ref<ListNode> end;
    s32 count;
};
struct World {
    u8 unknown_0[0x711C];
    Vec3 borderFirst;                                                     // x smallest, z largest
    Vec3 borderSecond;
    ZoneList borderZones[4];
};
#pragma pack(pop)
}
