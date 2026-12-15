#pragma once
#include "../auto/auto_support.h"

namespace game::hb66de0 {
#pragma pack(push, 1)
struct LuaStateOwner {
    u8 unknown_0[0x4];
    s32 state;
    u8 unknown_8[0x4];
    s32 placeShift;
    u8 unknown_10[0x4];
    u32 field_14;                                                         // here the 50 places of the game begin, or the address of the larger table
    u8 unknown_18[0x10];
    u32 magic;
    u8 unknown_2C[0x498];
    u32 placesUsed;
};
static_assert(sizeof(LuaStateOwner) == 0x4C8);
struct TrackedObject {
    u8 unknown_0[0x8];
    s32 place;
    u8 unknown_C[0x4];
    u8 isTracked;
    u8 unknown_11[0x3];
};
static_assert(sizeof(TrackedObject) == 0x14);
struct Place { Ref<TrackedObject> objects[5]; s32 count; };
static_assert(sizeof(Place) == 0x18);
struct PlaceTable { Place* places; u32 size; };
#pragma pack(pop)
}
