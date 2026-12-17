#pragma once
#include "../auto/auto_support.h"

namespace game::net_network_packet_statistics_destruct {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct NetworkPacketStatistics;
struct Object_5;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct NetworkPacketStatistics {
    s32 field_0;
    u8 unknown_4[7743736];
    Ref<Object_5> field_7628FC;
    u8 unknown_762900[0x4];
    Object_2 field_762904;
    Object_3 field_762910;
    Object_3 field_762920;
    u8 unknown_762930[0x207C];
    String field_7649AC;
};
static_assert(sizeof(NetworkPacketStatistics) == 7752116);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
#pragma pack(pop)
}
