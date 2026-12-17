#pragma once
#include "../auto/auto_support.h"

namespace game::net_x_live_voice_unregister_all_remote_talkers {
#pragma pack(push, 1)
struct XLiveVoice;
struct Object_2;
struct Object_3;

struct XLiveVoice {
    u8 unknown_0[0x78];
    Ref<Object_3> field_78;
    u32 field_7C;
    Ref<Object_2> field_80;
};
static_assert(sizeof(XLiveVoice) == 0x84);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
