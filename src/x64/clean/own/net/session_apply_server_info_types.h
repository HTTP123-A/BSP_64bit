#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_apply_server_info {
#pragma pack(push, 1)
struct Session {
    u8 unknown_0[0x100];
    char name[0x27];
    u8 field_127;
    u8 field_128;
    u8 field_129;
    u8 field_12A;
    u8 unknown_12B;
    u8 field_12C;
    u8 field_12D;
    u8 unknown_12E[0x2];
    u32 settings[14];
    u8 unknown_168;
    u8 field_169;
    u8 unknown_16A[0x2];
    float field_16C;
    s32 field_170;
    s32 field_174;
};
static_assert(sizeof(Session) == 0x178);
struct ServerInfo {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 field_19;
    char name[0x21];
    u8 field_3B;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
    float field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    s32 field_48;
    s32 field_4C;
    u32 settings[14];
};
static_assert(sizeof(ServerInfo) == 0x88);
#pragma pack(pop)
}
