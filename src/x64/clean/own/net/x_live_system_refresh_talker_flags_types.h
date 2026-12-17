#pragma once
#include "../auto/auto_support.h"

namespace game::net_x_live_system_refresh_talker_flags {
#pragma pack(push, 1)
struct XLiveVoice;
struct XLiveSystem;
struct PlayerNode;
struct PlayerList;

struct XLiveVoice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x1C24];
    XLiveVoice field_1C24;
    u8 unknown_1C28[0x118];
    float field_1D40;
};
static_assert(sizeof(XLiveSystem) == 0x1D44);
struct PlayerNode {
    Ref<PlayerNode> next;
    u8 unknown_4[0x30];
    s32 field_34;
    u8 field_38;
    u8 unknown_39[0x9];
    u8 field_42;
    u8 unknown_43[0x1];
};
static_assert(sizeof(PlayerNode) == 0x44);
struct PlayerList {
    u8 unknown_0[0x4];
    Ref<PlayerNode> head;
};
static_assert(sizeof(PlayerList) == 0x8);
#pragma pack(pop)
}
