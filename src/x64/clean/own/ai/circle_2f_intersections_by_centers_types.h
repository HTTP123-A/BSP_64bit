#pragma once
#include "../auto/auto_support.h"

namespace game::ai_circle_2f_intersections_by_centers {
#pragma pack(push, 1)
struct Circle2f;
struct Object_2;
struct Object_3;
struct Object_4;
struct Vector2f;
struct Object_6;

struct Circle2f {
    float centre;
    float field_4;
};
static_assert(sizeof(Circle2f) == 0x8);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_6 {
    double field_0;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
