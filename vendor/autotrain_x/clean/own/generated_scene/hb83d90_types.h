#pragma once
#include "../auto/auto_support.h"

namespace game::hb83d90 {
#pragma pack(push, 1)
struct ListNode {
    Ref<ListNode> next;
};
struct List {
    u8 unknown_0[0x4];
    Ref<ListNode> end;
};
struct ListPlace {
    Ref<List> list;
    Ref<ListNode> node;
};
static_assert(sizeof(ListPlace) == 8);
struct SceneRegistry {
    u8 unknown_0[0x4];
    List list;
};
#pragma pack(pop)
}
