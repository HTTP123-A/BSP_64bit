#pragma once
#include "../auto/auto_support.h"

namespace game::h8a7200 {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct ObjectHandle;
struct Object_7;
struct Object_8;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_5 {
    u8 unknown_0[0x48];
    Ref<Object_7> field_48;
};
static_assert(sizeof(Object_5) == 0x4C);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
struct Object_7 {
    u8 unknown_0[0x44];
    Ref<Object_7> field_44;
    u8 unknown_48[0x3AC];
    Ref<Object_8> field_3F4;
};
static_assert(sizeof(Object_7) == 0x3F8);
struct Object_8 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_8) == 0x84);
#pragma pack(pop)
}
