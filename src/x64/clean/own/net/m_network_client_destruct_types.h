#pragma once
#include "../auto/auto_support.h"

namespace game::net_m_network_client_destruct {
#pragma pack(push, 1)
struct MNetworkClient;
struct Object_2;

struct MNetworkClient {
    s32 field_0;
    u8 unknown_4[0xA0];
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    u8 unknown_B0[0x4];
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    Ref<Object_2> field_C0;
};
static_assert(sizeof(MNetworkClient) == 0xC4);
struct Object_2 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
#pragma pack(pop)
}
