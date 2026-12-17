#pragma once
#include "../auto/auto_support.h"

namespace game::mission_load_decode_table_by_number_key {
#pragma pack(push, 1)
struct LuaObject {
    s32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
template <class T> struct Vector {
    u32 field_0;
    Ref<T> first, last, room;
    bool has(u32 i) const { return first && i < u32(last.get() - first.get()); }
};
// what the functions of this family get by value; they destroy it
struct StringCall {
    LuaObject table;
    String key;
};
static_assert(sizeof(StringCall) == 0x1C);
struct NumberCall {
    LuaObject table;
    float key;
};
static_assert(sizeof(NumberCall) == 0x18);
#pragma pack(pop)
}
