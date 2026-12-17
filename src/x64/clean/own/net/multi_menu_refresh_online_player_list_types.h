#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_menu_refresh_online_player_list {
#pragma pack(push, 1)
struct CharacterString;
struct OnlinePlayerInfo;
struct PlayerNode;
struct PlayerList;
struct OnlineService;

struct CharacterString {
    u32 unknown_0;
    union {
        char inside[16];
        Ref<char> outside;
    };
    u32 length;
    u32 capacity;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct OnlinePlayerInfo {
    CharacterString name;
    u8 unknown_1C[0x10];
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x7];
    u8 field_38;
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
    u8 unknown_3C[0x4];
};
static_assert(sizeof(OnlinePlayerInfo) == 0x40);
struct PlayerNode {
    Ref<PlayerNode> next;
    Ref<PlayerNode> previous;
    OnlinePlayerInfo info;
};
static_assert(sizeof(PlayerNode) == 0x48);
struct PlayerList {
    u32 unknown_0;
    Ref<PlayerNode> head;
    s32 count;
};
static_assert(sizeof(PlayerList) == 0xC);
struct OnlineService {
    u32 table;
};
static_assert(sizeof(OnlineService) == 0x4);
#pragma pack(pop)
}
