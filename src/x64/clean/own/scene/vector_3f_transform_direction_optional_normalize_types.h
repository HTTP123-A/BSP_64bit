#pragma once
#include "../auto/auto_support.h"

namespace game::scene_vector_3f_transform_direction_optional_normalize {
#pragma pack(push, 1)
struct Vector3f;
struct Object_2;

struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_2) == 0x2C);
#pragma pack(pop)
}
