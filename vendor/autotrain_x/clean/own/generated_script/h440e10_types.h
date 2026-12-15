#pragma once
#include "../auto/auto_support.h"

namespace game::h440e10 {
#pragma pack(push, 1)
struct GunBase;
struct LuaObject;
struct Object_4;

struct GunBase {
    u8 unknown_0[0x354];
    Ref<Object_4> field_354;
};
static_assert(sizeof(GunBase) == 0x358);
struct LuaObject {
    u32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
struct Object_4 {
    u8 unknown_0[0x6C];
    s32 field_6C;
};
static_assert(sizeof(Object_4) == 0x70);
#pragma pack(pop)
}
