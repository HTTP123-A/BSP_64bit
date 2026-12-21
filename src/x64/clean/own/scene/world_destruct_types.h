#pragma once
#include "../auto/auto_support.h"

namespace game::scene_world_destruct {
#pragma pack(push, 1)
struct MissionEntity {
    u8 unknown_0[0x44];
    Ref<MissionEntity> nextEntity;
};
struct SceneNode {
    u8 unknown_0[0x38];
    Ref<SceneNode> nextNode;
    Ref<SceneNode> parent;
    u8 unknown_40[0x1C];
    u8 field_5C;
    u8 unknown_5D[0x1];
    u8 field_5E;
    u8 unknown_5F[0xD];
    s32 field_6C;
};
struct ListNode {
    Ref<ListNode> next;
    Ref<ListNode> before;
};
struct Object_6 {
    u8 unknown_0[0x4];
    s32 users;
};
struct World {
    u32 table;
    Ref<Ref<SceneNode>> nodes;
    Ref<Ref<MissionEntity>> entities;
    u32 field_C;
    u8 unknown_10[0x8];
    u32 headers;
    u8 lists[0x488], movedChainState[9];
    u8 unknown_4AD[0x7];
    Ref<ListNode> listEnd;
    s32 listCount;
};
#pragma pack(pop)
}
