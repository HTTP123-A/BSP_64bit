#pragma once
#include "../auto/auto_support.h"

namespace game::ships_recon_tables_install {
#pragma pack(push, 1)
struct ReconTableScope;
struct Object_2;
struct Object_3;
struct LuaInstance;
struct Object_5;

struct ReconTableScope {
    s32 vtable00;
    Ref<Object_5> field_4;
};
static_assert(sizeof(ReconTableScope) == 0x8);
struct Object_2 {
    u8 unknown_0[0x1A08];
    Ref<Object_3> field_1A08;
};
static_assert(sizeof(Object_2) == 0x1A0C);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<LuaInstance> luaInstance_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct LuaInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaInstance) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
