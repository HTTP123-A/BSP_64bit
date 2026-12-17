#pragma once
#include "../auto/auto_support.h"

namespace game::planes_air_ops_site_write_state {
#pragma pack(push, 1)
struct AirOpsSite;
struct SaveWriter;
struct FollowObserverMember;
struct Object_4;

struct AirOpsSite {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x2C];
    Ref<Object_4> field_34;
    s32 field_38;
    u8 unknown_3C[0x4];
    float field_40;
};
static_assert(sizeof(AirOpsSite) == 0x44);
struct SaveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveWriter) == 0x4);
struct FollowObserverMember {
    u32 table;
    u32 words[5];
};
static_assert(sizeof(FollowObserverMember) == 0x18);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
