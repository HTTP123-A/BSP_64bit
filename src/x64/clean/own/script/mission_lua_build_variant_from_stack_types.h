#pragma once
#include "../auto/auto_support.h"

namespace game::script_mission_lua_build_variant_from_stack {
#pragma pack(push, 1)
struct LuaStack;
struct MissionLua {
    s32 vptr;
    Ref<LuaStack> stack;
};
struct Variant {
    s32 vptr;
    s32 type;                                                             // -1: nothing, 6: nil
    s32 value[3];
};
static_assert(sizeof(Variant) == 0x14);
struct NetTableKey {
    s32 isText;
    String text;
    s32 number;
};
static_assert(sizeof(NetTableKey) == 0x10);
struct VariantMap { s32 words[3]; };
struct VariantMapPlace { s32 words[2]; };
struct LuaVariantPair { s32 words[8]; };
#pragma pack(pop)
}
