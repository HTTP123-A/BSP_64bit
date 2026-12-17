#pragma once
#include "../auto/auto_support.h"

namespace game::scene_device_relay_hit {
#pragma pack(push, 1)
struct GunBase;
struct Object_2;
struct Object_3;
struct Object_4;

struct GunBase {
    u8 unknown_0[0x3C];
    Ref<Object_4> field_3C;
};
static_assert(sizeof(GunBase) == 0x40);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    u8 unknown_8[0x2C];
    s32 field_34;
};
static_assert(sizeof(Object_2) == 0x38);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
