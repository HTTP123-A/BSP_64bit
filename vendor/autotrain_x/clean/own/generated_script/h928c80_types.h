#pragma once
#include "../auto/auto_support.h"

namespace game::h928c80 {
#pragma pack(push, 1)
struct LockHolder { u32 table; Ref<Lock> lock; };
struct LuaObject { u32 words[5]; };
struct NavPoint {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x90];
    s32 party;
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
    u8 unknown_108[0x4C];
    String name;
    u8 unknown_15C[0x18];
    u16 number;
    u8 unknown_176[0x2];
    s32 luaSelf;
};
static_assert(sizeof(NavPoint) == 0x17C);
#pragma pack(pop)
}
