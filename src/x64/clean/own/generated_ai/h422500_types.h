#pragma once
#include "../auto/auto_support.h"

namespace game::h422500 {
#pragma pack(push, 1)
struct Vec2;
struct Corner;
struct AvoidZone;
struct AvoidZoneManager;
struct Vec2 {
    float x, z;
};
static_assert(sizeof(Vec2) == 0x8);
struct Corner {
    Vec2 place;
    u8 unknown_8[0x14];
    float turn;
};
static_assert(sizeof(Corner) == 0x20);
struct AvoidZone {
    Ref<Ref<Corner>> corners;        // a closed line
    s32 count;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(AvoidZone) == 0x10);
struct AvoidZoneManager {
    u32 vtable;
};
static_assert(sizeof(AvoidZoneManager) == 0x4);
#pragma pack(pop)
}
