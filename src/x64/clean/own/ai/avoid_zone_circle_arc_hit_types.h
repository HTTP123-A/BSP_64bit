#pragma once
#include "../auto/auto_support.h"

namespace game::ai_avoid_zone_circle_arc_hit {
#pragma pack(push, 1)
struct AvoidZone;
struct Geometry;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;

struct AvoidZone {
    Ref<Object_6> corners;
    s32 count;
    u8 unknown_8[0xC];
    float low;
    float field_18;
    float high;
    float field_20;
};
static_assert(sizeof(AvoidZone) == 0x24);
struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_4) == 0x20);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    Ref<Object_3> field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
