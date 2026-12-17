#pragma once
#include "../auto/auto_support.h"

namespace game::mission_load_resolve_table_ref_by_number_key {
#pragma pack(push, 1)
struct LuaObject;

struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    float owned;
};
static_assert(sizeof(LuaObject) == 0x18);
#pragma pack(pop)
}
