#pragma once
#include "../auto/auto_support.h"

namespace game::h41a200 {
#pragma pack(push, 1)
struct AvoidZone;
struct Vector2f;
struct Corner;

struct AvoidZone {
    Ref<Ref<Corner>> corners;
    s32 count;
};
static_assert(sizeof(AvoidZone) == 0x8);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Corner {
    float field_0;
    float field_4;
    float directionX;
    float directionZ;
    Vector2f bisector;
    float length;
    float turn;
};
static_assert(sizeof(Corner) == 0x20);
#pragma pack(pop)
}
