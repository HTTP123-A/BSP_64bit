#pragma once
#include "../auto/auto_support.h"

namespace game::menu_online_signin_begin_user {
#pragma pack(push, 1)
struct OnlineSignin;

struct OnlineSignin {
    u8 unknown_0[0x24];
    s32 field_24;
    u8 unknown_28[0x64];
    s32 items_8C[1];
    u8 unknown_90[0x320];
    s32 field_3B0;
    s32 field_3B4;
    u8 unknown_3B8[0x31];
    u8 field_3E9;
    u8 unknown_3EA[0x2];
};
static_assert(sizeof(OnlineSignin) == 0x3EC);
#pragma pack(pop)
}
