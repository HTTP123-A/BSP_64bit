#pragma once
#include "../auto/auto_support.h"

namespace game::h5d0770 {
#pragma pack(push, 1)
struct MultiChatScreen;
struct VoiceMuteTable;
struct Object_2;
struct Object_4;

struct MultiChatScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiChatScreen) == 0x4);
struct VoiceMuteTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceMuteTable) == 0x4);
struct Object_2 {
    u8 unknown_0[0x18CC];
    Ref<Object_4> items_18CC[493];
    VoiceMuteTable field_2080;
};
static_assert(sizeof(Object_2) == 0x2084);
struct Object_4 {
    u8 unknown_0[0x80];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_4) == 0x88);
#pragma pack(pop)
}
