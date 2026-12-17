#pragma once
#include "../auto/auto_support.h"

namespace game::net_x_live_session_arbitration_register {
#pragma pack(push, 1)
struct XLiveSession;

struct XLiveSession {
    u8 unknown_0[0x108];
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
    s32 field_12C;
};
static_assert(sizeof(XLiveSession) == 0x130);
#pragma pack(pop)
}
