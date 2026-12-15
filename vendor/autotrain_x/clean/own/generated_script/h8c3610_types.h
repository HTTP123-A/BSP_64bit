#pragma once
#include "../auto/auto_support.h"

namespace game::h8c3610 {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_5;
struct ObjectHandle;
struct Object_7;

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
    u8 unknown_48[0x12C];
    u16 field_174;
    u8 unknown_176[0x216];
    s32 field_38C;
};
static_assert(sizeof(Object_7) == 0x390);
#pragma pack(pop)
}
