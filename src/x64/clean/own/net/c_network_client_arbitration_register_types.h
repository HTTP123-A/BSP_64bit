#pragma once
#include "../auto/auto_support.h"

namespace game::net_c_network_client_arbitration_register {
#pragma pack(push, 1)
struct BSP;

struct BSP {
    u8 unknown_0[0x8E0];
    s32 field_8E0;
    s32 field_8E4;
    s32 field_8E8;
    s32 field_8EC;
    s32 field_8F0;
    s32 field_8F4;
    s32 field_8F8;
    s32 field_8FC;
    s32 field_900;
    s32 field_904;
};
static_assert(sizeof(BSP) == 0x908);
#pragma pack(pop)
}
