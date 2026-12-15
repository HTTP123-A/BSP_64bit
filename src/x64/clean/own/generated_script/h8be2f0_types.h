#pragma once
#include "../auto/auto_support.h"

namespace game::h8be2f0 {
#pragma pack(push, 1)
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct Object_6;
struct Object_7;

struct LuaObject {
    u8 unknown_0[0x14];
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4C8];
};
static_assert(sizeof(LuaStateOwner) == 0x4C8);
struct Object_5 {
    u8 unknown_0[0x50];
    Ref<Object_6> field_50;
};
static_assert(sizeof(Object_5) == 0x54);
struct Object_6 {
    u8 unknown_0[0x44];
    s32 field_44;
};
static_assert(sizeof(Object_6) == 0x48);
struct Object_7 {
    u8 unknown_0[0x900];
    s32 field_900;
};
static_assert(sizeof(Object_7) == 0x904);
#pragma pack(pop)
}
