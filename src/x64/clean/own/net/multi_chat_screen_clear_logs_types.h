#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_chat_screen_clear_logs {
#pragma pack(push, 1)
struct Node {
    Ref<Node> next, before;
    u8 value[1];
};
struct NodeList {                                                         // std::list
    u32 allocator;
    Ref<Node> head;
    s32 count;
};
struct MultiChatScreen {
    u8 unknown_0[0x44];
    u32 widgets[3];
    u8 unknown_50[0x18];
    NodeList overlay, history, all;
    u8 unknown_8C[0x1];
    u8 field_8D;
    u8 unknown_8E[0x2];
};
static_assert(sizeof(MultiChatScreen) == 0x90);
#pragma pack(pop)
}
