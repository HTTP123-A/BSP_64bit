#pragma once
#include "../auto/auto_support.h"

namespace game::effects_material_create_for_effect_name {
#pragma pack(push, 1)
struct Material;
struct Object_2;
struct Object_3;

struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
