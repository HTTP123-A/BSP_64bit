#pragma once
#include "../auto/auto_support.h"

namespace game::ai_circle_2d_tangent_chord {
#pragma pack(push, 1)
struct Circle2D;
struct Object_2;
struct Object_3;
struct Object_4;

struct Circle2D {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Circle2D) == 0xC);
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
#pragma pack(pop)
}
