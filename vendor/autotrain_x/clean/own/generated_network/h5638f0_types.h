#pragma once
#include "../auto/auto_support.h"

namespace game::h5638f0 {
#pragma pack(push, 1)
struct LuaObject;
struct LuaStateOwner;
struct IntegerVector;
struct LeaderboardRow;
struct RowVector;
struct VectorPlace;

struct LuaObject {
    u32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4C8];
};
static_assert(sizeof(LuaStateOwner) == 0x4C8);
struct IntegerVector {
    u32 unknown_0;
    Ref<s32> first;
    Ref<s32> last;
    Ref<s32> end;
};
static_assert(sizeof(IntegerVector) == 0x10);
struct LeaderboardRow {
    s32 id;
    String name;
    String columnName;
    String description;
    s32 columnCount;
    s32 columns[8];
};
static_assert(sizeof(LeaderboardRow) == 0x40);
struct RowVector {
    u32 unknown_0;
    Ref<LeaderboardRow> first;
    Ref<LeaderboardRow> last;
    Ref<LeaderboardRow> end;
};
static_assert(sizeof(RowVector) == 0x10);
struct VectorPlace {
    u32 vector;
    u32 item;
};
static_assert(sizeof(VectorPlace) == 0x8);
#pragma pack(pop)
}
